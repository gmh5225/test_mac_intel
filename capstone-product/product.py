from pathlib import Path
import hashlib
import io
import json
import os
import platform
import random
import shutil
import subprocess as sp
import sys
import tempfile
import xml.etree.ElementTree as ET
from elftools.elf.elffile import ELFFile

import corpus

root = Path(__file__).resolve().parent
neverd = root.parent / "neverd"
capstone = neverd / "third_party/capstone"
llvm_source = neverd / "third_party/llvm-project"
out = root.parent / "product-evidence"
out.mkdir(exist_ok=True)
meta = json.loads((root / "source.json").read_bytes())


def save(name, value):
    (out / (name + ".json")).write_text(json.dumps(value, indent=2) + "\n")


def get(*args, **kwargs):
    return sp.check_output(args, text=True, **kwargs).strip()


def git(repo, *args):
    return get("git", "-C", repo, *args)


failures=[]
def run(args, label, cwd=None,record=False):
    print(label, flush=True)
    with (out / (label + ".log")).open("w") as log:
        result = sp.run(args, cwd=cwd, stdout=log, stderr=sp.STDOUT)
    if result.returncode:
        print((out / (label + ".log")).read_text(errors="replace")[-5000:], flush=True)
        if record:
            failures.append(label)
            save('failed-checks',failures)
        else:result.check_returncode()


assert git(neverd, "rev-parse", "HEAD") == meta["dev"]
assert git(neverd, "rev-parse", "HEAD:third_party/capstone") == git(capstone, "rev-parse", "HEAD") == meta["checkout"]
remote = git(llvm_source, "ls-remote", "origin", "refs/heads/main").split()[0]
if git(llvm_source, "rev-parse", "HEAD") != remote:
    run(["git", "-C", llvm_source, "fetch", "--depth", "1", "origin", "refs/heads/main"], "refresh-llvm")
    run(["git", "-C", llvm_source, "checkout", "--detach", "FETCH_HEAD"], "checkout-llvm")
assert git(llvm_source, "rev-parse", "HEAD") == remote
assert all(hashlib.sha256((root / k).read_bytes()).hexdigest() == v for k, v in meta["patches"].items())
save("source", dict(meta, llvm=remote, llvm_main_at_start=remote, prebuilt=False))
save("cpu", json.loads(get("lscpu", "--json")))
work = Path(tempfile.mkdtemp(dir=os.environ["RUNNER_TEMP"]))

try:
    import fetch
    folder=work/'inputs'
    save("inputs",fetch.get(folder))
    save("samples",json.loads((folder/"samples.json").read_bytes()))
    deps={}; checks={}
    def receipt(stage):
        r=json.loads((build/"neverd-build-receipt.json").read_bytes())
        assert r["status"]=="success"
        deps[stage]=json.loads((build/"neverd-dependency-inputs.json").read_bytes())
        assert deps[stage]==deps["original"]
        assert git(llvm_source,"rev-parse","HEAD")==remote
        save("receipt-"+stage,r)
        save("deps",deps)

    build = work / "build"
    qt=Path(os.environ['RUNNER_TEMP'])/'Qt/6.12.0/gcc_64'
    assert (qt/'lib/cmake/Qt6').is_dir()
    os.environ.update(NW=str(neverd),WORKER_INPUT=str(work),WORKER_EVIDENCE=str(out),BUILD=str(build),
                      QT_QPA_PLATFORM='offscreen',LD_LIBRARY_PATH=str(qt/'lib'))
    portable=os.environ['PROBE_PROFILE']=='portable'
    options=['-DCMAKE_PREFIX_PATH='+str(qt),'-DNEVERD_BUILD_HARNESS=OFF']
    if portable:options+=['-DNEVERD_'+k+'=OFF'for k in ('ENABLE_TBB','ENABLE_HIGHWAY','ENABLE_SIMDUTF','ENABLE_MIMALLOC','WORKER_MIMALLOC')]
    run(["cmake", "-S", neverd, "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
         "-DCMAKE_C_COMPILER=clang-18", "-DCMAKE_CXX_COMPILER=clang++-18", "-DNEVERD_ENABLE_SEMANTIC_TESTS=ON",
         "-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers",
         "-DNEVERD_LLVM_PREBUILT=OFF", "-DBUILD_TESTING=ON", "-DNEVERD_ENABLE_WEB_ANALYSIS=OFF",
         "-DNEVERD_ENABLE_CPU_EMULATION=OFF", "-DNEVERD_ENABLE_DRIVER_EMULATION=OFF",
         "-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF", "-DNEVERD_BUILD_GUI=ON",*options, "-DNEVERD_BUILD_WORKER=ON", "-DNEVERD_ENABLE_SIMDJSON=ON"], "configure")
    assert "NEVERD_LLVM_PREBUILT:BOOL=OFF" in (build / "CMakeCache.txt").read_text()

    targets=['LLVMSwiftDemangle','neverd_shared','neverd-worker','neverd-gui']
    labels=['NeverDPipelineOutcomeTests','NeverDFunctionDisasmCAPITests','NeverDSessionFunctionDiscoveryTests','NeverDX86FunctionDiscoveryTests','NeverDJumpTableTests','NeverDX87CallGraphTests','NeverDRegistrationCalleeStackTests','NeverDExceptionEdgeTests','NeverDCortexMLoadTests']
    extra=['neverd-gui-tests','neverd-worker-test-server','neverd-worker-protocol-tests','neverd-worker-protocol-fallback-tests','neverd-worker-discovery-test-server']
    parallel=str(min(4,os.cpu_count() or 1))
    def build_targets(name,targets):
        run([sys.executable,neverd/'scripts/build.py',build,'--target',*targets,'--parallel',parallel],name,neverd)
    def verify(stage):
        report=out/(stage+'-ctest.xml')
        run(['ctest','--test-dir',build,'-C','Release','--output-on-failure','-j','3','--no-tests=error','--output-junit',report,'-L','^('+'|'.join(labels)+')$'],stage+'-ctest',neverd,record=True)
        items=ET.parse(report).findall('.//testcase')
        assert len(items)>880
        checks[stage]=dict(names=sorted(x.attrib['name'].split('  # GetParam() =',1)[0]for x in items),skips=sorted(x.attrib['name'].split('  # GetParam() =',1)[0] for x in items if x.find('skipped')is not None))
        save('checks',checks)
        run(['ctest','--test-dir',build,'-C','Release','--output-on-failure','--no-tests=error','-R','^(NeverDWorker(Protocol|ProtocolFallback|UnsizedListing|ModeGap|AnalysisSnapshot|DiscoveryReady)|NeverDGuiPaintedRowsScaled)$'],stage+'-workbench',neverd,record=True)
        run([build/'bin/neverd-gui-tests',*'aListingJumpFetchesEarlierRowsWhenScrolledUp searchDuringAJumpStartsWhereTheJumpLands listingSupersedesQueuedJumpsAndShowsTheDestination listingKeepsRowsWhenTheirGenerationIsPublished listingFirstContentPaintWaitsForCurrentRows listingRefreshKeepsItsContextAndArrows repeatedFunctionLinksReuseOnlyTheCurrentListingRevision anEditBringsTheLinesTheListingShows'.split()],stage+'-gui',neverd,record=True)
    hashes={}
    for stage,key in [('original','base_tree'),('entry','entry_tree')]:
        if stage=='entry':run(['git','apply','--index','--whitespace=error',root/'entry.patch'],'apply',neverd)
        assert git(neverd,'write-tree')==meta[key]
        build_targets('build-'+stage,targets+labels+extra)
        receipt(stage)
        assert git(neverd,'write-tree')==meta[key]
        assert not git(neverd,'diff','--name-only','--','lib','include','tools','unittests')
        run([sys.executable,root/'stage.py',stage],'stage-'+stage)
        verify(stage)
        probe=work/'interaction.cpp'
        run([sys.executable,root/'probe.py','apply',probe],'probe-'+stage,neverd)
        try:
            build_targets('jump-'+stage,['neverd-gui'])
            receipt(stage+'-jump')
            shutil.copy2(build/'bin/neverd-gui',work/stage/'neverd-jump')
        finally:
            run([sys.executable,root/'probe.py','reset',probe],'reset-'+stage,neverd)
        assert not git(neverd,'diff','--name-only','--','tools')
        hashes[stage]={k:hashlib.sha256((work/stage/k).read_bytes()).hexdigest()for k in ['neverd-worker','libneverd.so','neverd-gui','neverd-jump']}
        save('hashes',hashes)
    assert hashes['entry']['libneverd.so']!=hashes['original']['libneverd.so']
    for stage in ('original','entry'):
        env=dict(os.environ,LD_LIBRARY_PATH=str(work/stage)+':'+os.environ['LD_LIBRARY_PATH'])
        links=sp.check_output(['ldd',work/stage/'neverd-worker'],text=True,env=env)
        (out/(stage+'-ldd.log')).write_text(links)
        assert 'not found' not in links
        if 'libneverd.so =>' in links:assert str(work/stage/'libneverd.so') in links
    run([sys.executable,'-Bu',root/'pairs.py','12'],'measurement')
    assert set(checks['entry']['names']) == set(checks['original']['names']) | {'ResolverPendingCycles.OpaqueCallRulesOutJoinBeforeExpandingOtherWriters','ResolverPredicateDemand.MergesSkipOnlyIncompatibleExactComparisons','PipelineOutcome.KeepingEverySwitchBodyDefersCallEffects','ResolverPendingCycles.PresenceSharesTheFiniteWalkNotAnExpiredArm'}
    assert len(checks['entry']['names'])==len(checks['original']['names'])+4
    assert checks['entry']['skips']==checks['original']['skips']
    assert not failures,failures
    save('complete',dict(complete=True,profile=os.environ['PROBE_PROFILE'],llvm=remote))
finally:
    shutil.rmtree(work)

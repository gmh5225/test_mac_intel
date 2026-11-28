from pathlib import Path
import hashlib
import io
import json
import os
import re
import shlex
import shutil
import subprocess as sp

from elftools.elf.elffile import ELFFile

DECODER = ('X86DisassemblerDecoder.c', 'X86Disassembler.c')
PRINTER = ('X86IntelInstPrinter.c', 'X86IntelInstPrinterPrechecked.c', 'X86IntelInstPrinterNumbers.c')
SCOPES = {'base': (), 'decode': DECODER, 'print': PRINTER, 'both': DECODER + PRINTER}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def stages(r, w, build, lib, ice, flags, save):
    specs = json.loads((r / 'zstd.json').read_bytes())
    measured = json.loads((r / 'experiment.json').read_bytes())['provenance']
    assert not {v['text'] for v in specs.values()} & {v['text_sha256'] for v in measured.values()}
    commands = json.loads((build / 'compile_commands.json').read_bytes())
    units = {}
    for name in DECODER + PRINTER:
        matching = [c for c in commands if Path(c['file']).name == name]
        assert len(matching) == 1, (name, matching)
        cmd = matching[0]
        args = shlex.split(cmd['command'])
        obj = Path(cmd['directory']) / args[args.index('-o') + 1]
        units[name] = (args, cmd['directory'], obj)

    original = w / 'shipping.a'
    shutil.copyfile(lib, original)
    member_list = sp.check_output(['ar', 't', lib], text=True).splitlines()
    assert all(member_list.count(p.name) == 1 for _, _, p in units.values())
    hashes = {name: digest(obj.read_bytes()) for name, (_, _, obj) in units.items()}

    def make_objects(label, options):
        dest = w / label
        dest.mkdir()
        made = {}
        for name, (args, cwd, obj) in units.items():
            args = list(args)
            path = dest / obj.name
            args[args.index('-o') + 1] = str(path)
            sp.run([*args, *options], cwd=cwd, check=True)
            made[name] = path
        return made

    def archive(tag, members):
        out = w / (tag + '.a')
        shutil.copyfile(original, out)
        if members:
            sp.run(['ar', 'rDs', out, *members], check=True, stdout=sp.DEVNULL)
        assert sp.check_output(['ar', 't', out], text=True).splitlines() == member_list
        return out

    counted = make_objects('instrumented', ['-fprofile-generate'])
    tracers = {}
    for group in ('decode', 'print'):
        traced = archive('train-' + group, [counted[name] for name in SCOPES[group]])
        tracer = w / ('train-exe-' + group)
        sp.run(['clang++', w / 'driver.o', traced, ice, *flags, '-fprofile-generate', '-o', tracer], check=True)
        tracers[group] = tracer
    normal = w / 'train-control'
    sp.run(['clang++', w / 'driver.o', original, ice, *flags, '-o', normal], check=True)
    profiles, observations = {group: [] for group in tracers}, []
    for arch, meta in specs.items():
        deb = w / (arch + '-zstd.deb')
        sp.run(['curl','-fsSL','--retry','3','--max-time','90','-o',deb,meta['url']], check=True)
        assert digest(deb.read_bytes()) == meta['package']
        from profile_corpus import deb_binary
        data = deb_binary(deb, '', meta['member'].removeprefix('./'))
        assert digest(data) == meta['binary']
        section = ELFFile(io.BytesIO(data)).get_section_by_name('.text')
        code = section.data()
        assert digest(code) == meta['text'] and section['sh_addr'] == meta['address']
        sample, ext = w / 'train.text', w / 'train.tsv'
        sample.write_bytes(code)
        ext.write_text('0 %d %d\n' % (len(code),meta['address']))
        bits = '32' if arch == 'i386' else '64'
        # Only misses from the ordinary private text iteration reach the generic stage.
        for mode in (1,2):
            args = ['private',str(mode),'1',sample,ext,bits]
            expected = sp.check_output([normal,*args]).split()[2:]
            for group, tracer in tracers.items():
                raw = w / ('zstd-%s-%s-%d.profraw' % (arch, group, mode))
                observed = sp.check_output([tracer,*args],env=dict(os.environ,LLVM_PROFILE_FILE=str(raw))).split()[2:]
                assert observed == expected and int(expected[0]) > 50000 and raw.stat().st_size > 0
                profiles[group].append(raw)
                observations.append(dict(group=group, arch=arch, mode=mode, record=list(map(int,expected)), text_sha=meta['text']))
        for f in (sample,ext,deb):
            f.unlink()
    clang = Path(shutil.which('clang')).resolve()
    prof = clang.parent / 'llvm-profdata'
    if not prof.exists():
        prof = shutil.which('llvm-profdata-' + clang.name.split('-')[-1]) or shutil.which('llvm-profdata')
    profile = w / 'heldout.profdata'
    grouped = []
    summaries = {}
    for group, raw_files in profiles.items():
        merged = w / (group + '.profdata')
        sp.run([prof,'merge','-o',merged,*raw_files], check=True)
        grouped.append(merged)
        details = sp.check_output([prof,'show','--all-functions','--counts',merged], text=True)
        save('profile-' + group, dict(files=SCOPES[group], counts=details.splitlines()))
        functions = int(re.search(r'Total functions: (\d+)', details).group(1))
        maximum = int(re.search(r'Maximum function count: (\d+)', details).group(1))
        assert 'Instrumentation level: IR' in details and functions > 0 and maximum > 0
        summaries[group] = dict(files=SCOPES[group], functions=functions, maximum=maximum, sha=digest(merged.read_bytes()))
    sp.run([prof,'merge','-o',profile,*grouped], check=True)
    save('training-observations',dict(runs=observations,profile_sha=digest(profile.read_bytes()),bytes=profile.stat().st_size,compiler=sp.check_output(['clang','--version'],text=True),summaries=summaries))
    trained = make_objects('used', ['-fprofile-use='+str(profile), '-Werror=profile-instr-out-of-date'])
    base = r.parent / 'source'
    evidence = {}
    for tag, scope in SCOPES.items():
        selected = {name: trained[name] for name in scope}
        result = archive(tag,list(selected.values()))
        rec = {n:digest(sp.check_output(['ar','p',result,units[n][2].name])) for n in units}
        expect = {n:digest(p.read_bytes()) for n,p in selected.items()}
        assert rec == dict(hashes,**expect)
        if tag != 'base':
            assert any(rec[n] != hashes[n] for n in scope)
        sp.run(['clang++',w/'driver.o',result,ice,*flags,'-o',w/('x86-'+tag)],check=True)
        sp.run(['clang++',w/'foreign.o',w/'ref.o',result,*flags,'-o',w/('foreign-'+tag)],check=True)
        sp.run(['clang','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',result,'-Wl,--no-whole-archive','-o',w/(tag+'.so')],check=True)
        assert not any('__llvm_profile_' in ln for ln in sp.check_output(['nm','-u',w/('x86-'+tag)],text=True).splitlines())
        evidence[tag] = dict(objects=rec,archive=digest(result.read_bytes()),x86=digest((w/('x86-'+tag)).read_bytes()),foreign=digest((w/('foreign-'+tag)).read_bytes()))
    assert len({v['x86'] for v in evidence.values()}) == 4
    save('trained-objects',dict(stages=evidence,scopes=SCOPES,baseline=hashes,members=member_list,original_archive=digest(lib.read_bytes())))
    assert evidence['base']['archive'] == digest(lib.read_bytes())


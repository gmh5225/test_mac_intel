#!/usr/bin/env bash
set -euo pipefail
root=$PWD
ev=$root/evidence
cd nd
ulimit -c 0
sha256sum --check "$ev/libraries.txt"
export NEVERD_CEF_REDIST_12027_X64="$RUNNER_TEMP/cef.redist.x64.120.2.7.nupkg" NEVERD_REQUIRE_CEF_RESOURCE_CORPUS=1
test -s "$NEVERD_CEF_REDIST_12027_X64"
case "$1" in
  api)
    labels="^($(paste -sd'|' "$root/sdk/targets.txt")|NeverDPythonSDKUnitTests|NeverDBytePatchPythonIntegration|NeverDTranslationPythonIntegration|NeverDConcolicPythonIntegration|NeverDSimplifySurfaceAgreement)$"
    ;;
  semantic) labels='^NeverDSemanticTests$';;
  *) exit 2;;
esac
ctest --test-dir build-sdk -C Release -L "$labels" --no-tests=error --show-only=json-v1 >"$RUNNER_TEMP/$1.json"
python3 - "$RUNNER_TEMP/$1.json" "$root/sdk/targets.txt" "$1" "$ev/$1-counts.json" <<'PY'
import sys,collections,json
tests=json.load(open(sys.argv[1]))['tests']
labels=collections.Counter(x for t in tests for p in t['properties'] if p['name']=='LABELS' for x in p['value'])
json.dump(labels,open(sys.argv[4],'w'),sort_keys=True)
print('discovered',len(tests),labels.most_common(6))
if sys.argv[3]=='api':
  required=set(open(sys.argv[2]).read().split()+['NeverDPythonSDKUnitTests','NeverDBytePatchPythonIntegration','NeverDTranslationPythonIntegration','NeverDConcolicPythonIntegration','NeverDSimplifySurfaceAgreement'])
  assert not required-set(labels),required-set(labels)
  assert len(tests)>850
else:assert len(tests)>15000
PY
rc=0
ctest --test-dir build-sdk -C Release -L "$labels" --no-tests=error --output-on-failure --parallel 4 --output-junit "$ev/$1.xml" >"$ev/$1.log" 2>&1 || rc=$?
grep -E 'tests passed|Total Test time|\*\*\*Failed|\*\*\*Timeout' "$ev/$1.log" | cut -c1-192 | tail -25 || :
python3 - "$ev/$1.xml" "$1" <<'PY' || rc=7
import sys,xml.etree.ElementTree as et
s=et.parse(sys.argv[1]).getroot()
print(s.attrib)
passed=[t.get('name') for t in s.iter('testcase') if all(t.find(n) is None for n in ('failure','error','skipped'))]
if sys.argv[2]=='api':
  for q in ('PinnedCEF12027','OwnedScalarQueryCanCancelTimeOutAndRetryFreshLifting','RestrictedLLVMCPrintsANativeRegistrationFrame'):
    assert any(q in t for t in passed),q
PY
if test "$1" = api;then
  case_name=BinaryDiffSDK.OwnedScalarQueryCanCancelTimeOutAndRetryFreshLifting
  build-sdk/bin/NeverDBinaryDiffSDKTests --gtest_color=no --gtest_filter="$case_name" --gtest_repeat=256 >"$ev/lifts.log" 2>&1
  test "$(grep -Fc "[       OK ] $case_name " "$ev/lifts.log")" = 256
  ctest --test-dir build-sdk -C Release -L '^NeverDBinaryDiffSDKTests$' -R '(FunctionDetailCancellationCacheAndRefreshKeepState|ChangeObservationStopRefreshAndDeadlineShareOneJob|CallEffectInspectionCanCancelCacheAndRefresh|OwnedScalarQueryCanCancelTimeOutAndRetryFreshLifting)' --repeat until-fail:10 --no-tests=error --output-on-failure --parallel 3 >"$ev/stress.log" 2>&1
  test "$(grep -c 'BinaryDiffSDK\..*Passed' "$ev/stress.log")" = 40
  tail -6 "$ev/stress.log"
fi
sha256sum --check "$ev/libraries.txt"
if test "$1" = semantic; then
  ctest --test-dir build-sdk -C Release -L '^(NeverDMachOPointerRelocationBoundaryTests|NeverDLLVMCFrameMemoryTests|NeverDJumpTableTests)$' --no-tests=error --parallel 4 --output-on-failure --output-junit "$ev/related.xml" >"$ev/related.log" 2>&1 || rc=12
  python3 - "$ev/related.xml" <<'PY'
import sys,xml.etree.ElementTree as et
s=et.parse(sys.argv[1]).getroot()
print(s.attrib)
assert int(s.get('tests'))>=1200
for group in ('LLVMFrameSlotProof.', 'LLVMCFrameMemory.'):
    assert any(group in t.get('name') and not list(t.iter('skipped')) for t in s.iter('testcase')),group
assert any('ReachingStoreIterationsReuseOnlyIdenticalFootprints' in t.get('name') and not list(t.iter('skipped')) for t in s.iter('testcase'))
PY
fi
exit "$rc"

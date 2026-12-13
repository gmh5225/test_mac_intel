# NeverD exception tests on GitHub-hosted runners

Two workflows exercise the work for [NeverD issue 2995](https://github.com/NeverSight/NeverD/issues/2995).
They use hosted runners and require no attached devices.

## Choose a run

* [Exception comparisons](../.github/workflows/neverd-mobile-eh.yml) replays
  pinned fixtures on ten targets. The final job checks the revision, program
  list, execution modes and pass counts in the downloaded JSON reports.
* [Native source qualification](../.github/workflows/neverd-source-eh.yml)
  builds the production CLI from the NeverD revision pinned in that workflow.
  It runs the C++ and Rust tests plus the Go
  suite on Linux x64, Windows x64 and macOS ARM64. Each job keeps the exact
  source and submodule revisions with the test inventory and XML results.
  Tests that fail or skip inside the selected suites fail qualification.
  macOS excludes the GCC cases and a Linux x64 graph fixture.
  The same build runs the Python SDK and simplifier registrations. The
  `sdk.xml` report lists child outcomes, including optional skips. The job
  requires the byte overlay cases from the capability manifest, a CLI
  persistence check and the simplifier tests to pass.
  Each host repeats the primary scalar lift cancellation test 100 times and
  checks the complete binary comparison SDK suite separately.

Both workflows run on pushes to `codex/2995-mobile-eh`. The comparison job
watches this directory and its workflow file. The longer native build watches
only its own workflow file. Use **Re-run all jobs** on an existing run to
repeat it at the same commit. The workflows are isolated from the default branch.

## Related Release checks

The [Release workflow](../.github/workflows/neverd-release.yml) runs the
repository checks, source provenance and three Release profiles. The source
revision and submodules are recorded in each CTest artifact. Linux builds
the repository's pinned WDK samples for emulation and verifies the NeverC
compiler archive before enabling the extra compiler cases.
It runs Linux semantic and macOS patch tests while six jobs populate the
Windows compiler cache. A fresh Windows build then runs its focused profile.
Use the `ctest-outcomes.json` totals for each host. They already include
the results of the earlier emulation stage. The capability audit checks
individual claims separately from CTest. The [Windows context jobs](../.github/workflows/neverd-windows-context.yml)
cover x64 and ARM64.

The [Windows regression workflow](../.github/workflows/neverd-windows-repeat.yml)
checks NTFS file ownership and sharing, including a second writer in the
temporary directory. It runs Web MCP 50 times in isolation and 100 times
alongside 20 Object Inspector CLI runs. Ten further runs check native
timestamps. The `windows-regressions` artifact contains the source revision,
the individual results in `repeat.json` and the XML reports. Each run counts,
including failures. The [plugin process workflow](../.github/workflows/neverd-plugin-process.yml)
records a separate set of ten runs.

The comparisons below use the fixture revisions recorded in the two JSON
manifests. To check the current NeverD code, use the source revision in the
native qualification and Release artifacts.

## Read the comparison reports

| Target | Required observations | Environment |
| --- | ---: | --- |
| Android ARM64 | 42 | QEMU 10.2.1 user mode, Android 13 Bionic, Linux host kernel |
| Android x86-64 | 42 | Android 35 emulator on KVM |
| iOS ARM64 Simulator | 42 | Xcode 16.4 and iOS 18.5 |
| iPhoneOS ARM64 | 0 | 22 SDK links with Mach-O platform checks |
| Linux x64 | 8 | Go fatal path |
| Linux ARM64 | 90 | 62 C++ and Rust observations, 28 Go observations |
| macOS Intel | 94 | 48 C++ observations, 18 additional C++ and Rust observations, 28 Go observations |
| macOS ARM64 | 8 | Go fatal path |
| Windows x64 | 30 | 8 Go observations, 8 guarded catches, 14 runtime controls |
| Windows ARM64 | 84 | 8 Go fatal, 32 Go and CRT, 16 Rust abort, 14 unwind and original, 8 compiler comparisons, 6 runtime controls |

Each mobile build produces 22 translated programs across HighC and LLVM C.
The scalar C++ driver exercises both return and catch in one invocation. All
other programs run on normal and exceptional paths. Windows counts include
original programs and runtime controls. Some profiles exercise the same source
at different optimization levels. One test case can produce several observations.

The ARM64 Android job extracts the dynamic linker and Bionic libraries from a
checksum-pinned Android SDK image. Both programs run with `no_new_privs`
set. This lets the [Android signal handler](https://android.googlesource.com/platform/system/core/+/5fa5708025843fe24566401025d830f05a3a39e2/debuggerd/handler/debuggerd_handler.cpp)
re-raise the signal without the Android crash service. Rust abort still
requires the panic hook and status 134. APK installation and the Android
kernel are outside this check. The x86-64 job requires the hosted emulator serial, API and ABI.
The Apple jobs keep device SDK links separate from Simulator executions.

The fixtures and build drivers are selected by [mobile](inputs.json) and
[desktop](desktop.json) manifests. Each file must match its SHA-256 before
use. The C projections come from historical fixture commits. On Intel macOS,
the workflow checks source hashes and builds fresh originals on the runner.
The reports preserve both current and historical binary hashes since debug
paths can change. Windows ARM64 tests four historical Rust unwind refusals
separately from the newer executable FH3 cases.

The comparison workflow retains only JSON for seven days. Download its
artifacts to inspect individual records. From the root of this checkout,
verify a downloaded run with the GitHub CLI and Python 3 on Linux.

```bash
run=RUN_ID
repo=gmh5225/test_mac_intel
gh run download "$run" -R "$repo" --dir "receipts/$run"
export GITHUB_SHA=$(gh run view "$run" -R "$repo" --json headSha --jq .headSha)
GITHUB_STEP_SUMMARY="receipts/$run/report.md" python3 neverd-mobile-eh/report.py "receipts/$run"
python3 -B -m unittest discover -s neverd-mobile-eh
```

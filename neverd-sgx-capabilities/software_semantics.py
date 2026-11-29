#!/usr/bin/env python3
"""Run the hosted Linux x64 software owners and retain each execution result."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import xml.etree.ElementTree as ET

MODE = "X86ModeInterruptTest."
TESTS = {
    "NeverDX86PagingTests": [
        "X86PagingTest.EnclavePrivatePagesEnforcePagingIdentityAndEpcmPermissions",
        "X86LegacyExecutionTest.UD1FaultsWithoutReadingItsAddress",
        "X86LegacyExecutionTest.UD0FetchProfileSelectsTheOriginalFault",
    ],
    "NeverDX64ContinuationExportTests": [
        "X64ContinuationExportTest.SgxTransferRetainsPrefixedInstructionSites",
        "X64ContinuationExportTest.VmrunTransportsOriginalStateAndStopsAtVmexit",
    ],
    "NeverDX64PagedExecutionTests": [
        MODE + "TaskGateAndNestedIretPublishBothTaskBanks",
        MODE + "PartiallyLoadedIncomingTaskResumesTheOriginalTransfer",
        MODE + "VM86InterruptAndReturnUseEveryFrameSelector",
        MODE + "CompatibilityReturnsSelectTheDestinationCodeWidth",
        "X86ModeExecutionTest.CompiledFastCallReturnsToTheOriginalCompatibilityStream",
        "X86ModeExecutionTest.FarTransfersRetireTheirContinuationAfterDescriptorRepair",
        "X86ModeExecutionTest.OriginalModeWritesChooseTheNativeEventFrame",
        "X86ModeFastSystemTest.TransfersUseFullMsrsAndSelectDestinationWidth",
        "X86ModeFastSystemTest.SysenterMsrsUseProcessorAddressWidthBeforeTransfer",
        "X86ModeFastSystemTest.FaultsPrecedeFastTransferStateWrites",
        "X86ModeFastSystemTest.SingleStepUsesTheRetiredFullAddressAndStack",
        "X86ModeFastSystemTest.VM86EnterAndRealAddressFaultUseTheirOriginalModes",
        MODE + "DeadlineMsrReadsWritesAndMaskingUseGuestTime",
        MODE + "DeadlineAtHaltWaitsThroughSmiAndRsm",
        MODE + "OriginalDeadlineMsrsAndPendingEdgesMatchKvm",
        MODE + "SmiUsesPrivateRAMAndRsmHonorsFirmwareEdits",
        MODE + "SoftwareSmmSaveMapAndEditedRsmMatchKvm",
        MODE + "RsmRestoresNormalizedDebugStateAndRejectsInvalidControlsBeforePaeReload",
        MODE + "RsmDebugUsesFirmwareBeforeCommitAndRestoredTablesAfterCommit",
        MODE + "RsmChecksTheSaveImageBeforeBranchSingleStepping",
        MODE + "InactiveRsmDeliversOriginalUndefinedOpcode",
        MODE + "AuthenticatedCr8WriteSynchronizesTprBeforeTheNextEvent",
        MODE + "MachineCheckReportsRetainBankOwnershipAndPriority",
        MODE + "MachineCheckMsrReadAndAcknowledgeUseOriginalInstructions",
        MODE + "CorrectedErrorsCountToCmciAndKeepMaskedArrivals",
        MODE + "CmciNmiAndSmiUseTheExistingEventLatches",
        MODE + "StartupInputsRequireBindingAndRestartShutdown",
        MODE + "StartupInitStaysLatchedInSmmUntilRsmCompletes",
        "X86ModeSgxThreadTest.EnclaveNotificationResumeAndDecrementSelectCorrectFrames",
        "X86ModeSgxThreadTest.DebugOptInSelectsTrapAndBreakpointState",
        "X86ModeSgxThreadTest.NestedHandlerRepairsDivideAtOriginalInstruction",
        "X86ModeSgxThreadTest.AcceptedPagesRetainTheirBytesAndExtendPermissions",
        "X86ModeSgxThreadTest.AcceptDistinguishesPageAttributesFromTracking",
        "X86ModeSgxThreadTest.DynamicPageFaultsKeepOperandOrderAndOriginalPC",
        "X86ModeSgxThreadTest.TimestampAdmissionUsesEnclaveFeaturesAndTsd",
        "X86ModeSgxThreadTest.AcceptRetainsSecinfoAcrossRepeatedPageTableRepair",
        "X86ModeSgxThreadTest.CompiledBodiesUseTheAcceptedPrivatePage",
        "X86ModeSgxThreadTest.PendingVirtualInterruptRestartsEnclaveExit",
        "X86ModeSgxThreadTest.PrefixedTransfersPreserveNextPCAndFullOperands",
        "X86ModeSgxThreadTest.EncluEncodingFaultsPrecedeLeafAndOperandAccess",
        "X86ModeSgxThreadTest.EnclaveKeyAndReportFaultBeforePrivateOperands",
        "X86ModeSgxThreadTest.BoundKeyPlatformChecksVersionsBeforeWriting",
        "X86ModeSgxThreadTest.WideKeyWritesExactly32BytesWithAnAliasedRequest",
        "X86ModeSgxThreadTest.WideKeyDoesNotReuseThe128BitProvider",
        "X86ModeSgxThreadTest.Report2RejectsTheFullSubtypeAfterCheckingOperands",
        "X86ModeSgxThreadTest.Report2AuthenticatesAllFieldsBeforePublishing",
        "X86ModeSgxThreadTest.CompiledBodiesReadTheUpperHalfOfTheWideKey",
        "X86ModeSgxThreadTest.VerifyReportAuthenticatesTheFullPrefixAfterCPUSVN",
        "X86ModeSgxThreadTest.VerifyReportConsumesAnIssuedEnclaveReport",
        "X86ModeSgxThreadTest.VerifyReportChecksTheLegacyHeaderBeforeVersionAndMAC",
        "X86ModeSgxThreadTest.VerifyReportPreservesTheInstructionWithAnUnboundProfile",
        "X86ModeSgxThreadTest.VerifyReportRetiresOnlyWithDeterminateResults",
        "X86ModeSgxThreadTest.VerifyReportRejectsUnenumeratedProcessorBindings",
        "X86ModeSgxThreadTest.LocalReportMatchesIntelSDKWithAliasedDataAndOutput",
        "X86ModeSgxThreadTest.ReportSerializesKssIdentityAndZeroesReservedBytes",
        "X86ModeSgxThreadTest.KeyAndReportCheckOperandsInArchitecturalOrder",
        "X86ModeSgxThreadTest.KeyErrorsRetireWithoutWritingOutputOrLeavingEnclave",
        "X86ModeSgxThreadTest.KeyRequestSurvivesOutputPageTableBackingRepair",
        "X86ModeSgxThreadTest.ValidKeyAndReportRequirePlatformStateAfterOperandChecks",
        "X64PagedExecutionTest.PagedEntriesEndAtPrefixFaults",
        "X64PagedExecutionTest.PrefixLengthFaultAuthenticatesOnlyTheFirst15Bytes",
        "X64PagedExecutionBreakpointTest.PrefixLengthFaultWithUnboundPriority",
        "X86ModeSgxTest.SoftwareEnclaveResumesFromSSAAfterIRQAndInstructionFaults",
    ],
    "NeverDX86LegacySourceTests": [
        "Compilers/X86LegacySourceTest.OriginalUD1FaultsWithoutReadingMemory/ClangO0",
        "Compilers/X86LegacySourceTest.OriginalUD1FaultsWithoutReadingMemory/ClangO2",
        "Compilers/X86LegacySourceTest.OriginalUD1FaultsWithoutReadingMemory/NeverCO0",
        "Compilers/X86LegacySourceTest.OriginalUD1FaultsWithoutReadingMemory/NeverCO2",
        "Compilers/X86LegacySourceTest.OriginalUD0UsesTheBoundFetchProfile/ClangO0",
        "Compilers/X86LegacySourceTest.OriginalUD0UsesTheBoundFetchProfile/ClangO2",
        "Compilers/X86LegacySourceTest.OriginalUD0UsesTheBoundFetchProfile/NeverCO0",
        "Compilers/X86LegacySourceTest.OriginalUD0UsesTheBoundFetchProfile/NeverCO2",
    ],
}
KVM_ORACLE = "X86ModeExecutionTest.OriginalModeWritesChooseTheNativeEventFrame"

CET = "X86ModeCETEventTest."
CET_KVM = (CET + "OriginalSupervisorCetInterruptAndIretMatchKvm",
           CET + "OriginalSupervisorBusyTokensAndUserWritesMatchKvm",
           CET + "OriginalFarReturnsMatchKvmShadowTokens")
CET_SOFTWARE = (CET + "InterruptAndIretTransferPrivilegeAndIstStacks",
                CET + "GeneratedInterruptAndIretUseTheLiveCetBanks",
                CET + "SupervisorBusyTokensAndUserWritesUseTheirOwnControls",
                CET + "FarReturnsCheckFramesAndReleaseOnlyOuterTokens")

CET_FAST_MODEL = CET + "FastSystemTransfersAndMsrsUseLiveShadowRegisters"
CET_FAST_KVM = CET + "OriginalFastSystemTransfersAndMsrsMatchKvm"

EXECUTION_COUNTS = {
    CET_FAST_KVM: ("cet_system_steps", 21),
    "X86SystemStateSource.GenericX64CUsesFunctionTargetForNativeShadowBuiltins": ("native_c_modules", 20),
    CET_SOFTWARE[1]: ("compiled_executions", 8),
    CET_KVM[0]: ("cet_interrupt_roundtrips", 4),
    CET_KVM[1]: ("supervisor_shadow_instructions", 6),
    CET_KVM[2]: ("cet_far_returns", 2),
    MODE + "SoftwareSmmSaveMapAndEditedRsmMatchKvm": ("kvm_save_maps", 2),
    MODE + "RsmChecksTheSaveImageBeforeBranchSingleStepping": ("software_profile_cases", 9),
    "X86ModeSgxThreadTest.CompiledBodiesUseTheAcceptedPrivatePage": ("compiled_executions", 8),
    "X86ModeSgxThreadTest.CompiledBodiesReadTheUpperHalfOfTheWideKey": ("compiled_executions", 8),
    "X86ModeSgxThreadTest.VerifyReportAuthenticatesTheFullPrefixAfterCPUSVN": ("verification_cases", 10),
    "X86ModeSgxThreadTest.VerifyReportChecksTheLegacyHeaderBeforeVersionAndMAC": ("legacy_verification_cases", 10),
    KVM_ORACLE: ("continuous_native_event_comparisons", 5),
    MODE + "OriginalDeadlineMsrsAndPendingEdgesMatchKvm": ("cpu_comparisons", 8),
    MODE + "OriginalPeerIpiAndDeviceInterruptsMatchKvm": ("peer_device_stages", 5),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("source", "build", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    compiler = os.environ["NEVERD_TEST_NEVERC"]
    revision = subprocess.check_output(["git", "-C", args.source, "rev-parse", "HEAD"], text=True).strip()
    report = {"source_commit": revision, "neverc_version": subprocess.check_output(
        [compiler, "--version"], text=True).strip(), "cases": []}
    failed = False
    expected_count = 0
    suites = dict(TESTS)
    if "X64ShadowStackOperandsAndFlagsSurviveBothCRoutes" in (
            args.source / "unittests/lift/x86_64/X86VirtualizationSourceTests.cpp").read_text():
        suites["NeverDX86VirtualizationSourceTests"] = [
            "X86SystemStateSource.X64ShadowStackOperandsAndFlagsSurviveBothCRoutes"]
        suites["NeverDX86RdSspAccuracyTests"] = [
            "X86RdSspContract.ShadowMutatorsRetainAddressCountAndCarryAtTheInstruction"]
    native_shadow = "GenericX64CUsesFunctionTargetForNativeShadowBuiltins"
    if native_shadow in (args.source / "unittests/lift/x86_64/X86VirtualizationSourceTests.cpp").read_text():
        suites["NeverDX86VirtualizationSourceTests"].append("X86SystemStateSource." + native_shadow)
    for binary, names in suites.items():
        if (binary == "NeverDX64PagedExecutionTests" and
            (args.source / "lib/analysis/arch/x86_64/X86SgxSupervisor.cpp").is_file()):
            names = names + [
                MODE + "GuestWritesX2ApicAndPeerAcceptsAtBoundary",
                "X86InterruptRouterTest.LogicalMulticastAndIpiShorthandsUseIndependentBanks",
                "X86InterruptRouterTest.DeviceEdgesLevelsMaskAndDirectedEOI",
                "X86ModeSgxThreadTest.ProtectionKeysUseSelectedStandardStateAndCPInfo",
                "X86ModeSgxSupervisorTest.ConstructionMeasurementAndPageLifecycle",
                "X86ModeSgxSupervisorTest.PrefixAndOperandFaultsDoNotPublishEPC",
                "X86ModeSgxSupervisorTest.InitializesOnlyTheMeasuredEnclaveWithAnAuthorizedSignature",
                "X86ModeSgxSupervisorTest.AuthenticatedPagingRelocationTrackingAndReplay",
                "X86ModeSgxSupervisorTest.PagedSECSRetainsMeasurementOnADifferentEPCPage",
            ]
        xml = output / (binary + ".xml")
        log = output / (binary + ".log")
        if (args.source / "lib/analysis/arch/x86_64/X86SgxCET.cpp").is_file():
            if binary == "NeverDX86PagingTests":
                names = names + ["X86PagingTest.ShadowStackPageRightsAndFaultCodeUseEveryPagingLevel"]
            if binary == "NeverDX64PagedExecutionTests":
                names = names + ["X86ModeSgxThreadTest.CETSaveAreaShadowAccessAndResumeUseTheSelectedThread"]
        if (binary == "NeverDX64PagedExecutionTests" and
                (args.source / "lib/analysis/arch/x86_64/X86SgxCETBranch.cpp").is_file()):
            names = names + [
                "X86ModeSgxSupervisorTest.AugmentRestrictAndTrimRequireTheCorrectPageState",
                "X86ModeSgxThreadTest.ExtendedComponentsCrossPagesAndHonorXstateBV",
                "X86ModeSgxThreadTest.NearTransfersCheckReturnAddressesAndIndirectTargets",
                "X86InterruptRouterTest.RemappedDevicesAndIpisSharePrioritiesAndInterruptBanks",
            ]
        if (binary == "NeverDX64PagedExecutionTests" and
                (args.source / "lib/analysis/arch/x86_64/X86SgxShadowStack.cpp").is_file()):
            names = names + ["X86ModeSgxThreadTest.FreshShadowStackLinksRestoresAndChecksItsTokens"]
        if (binary == "NeverDX64PagedExecutionTests" and
                (args.source / "unittests/translate/x86/X86ModeSgxXStateTests.inc").is_file()):
            names = names + [
                "X86ModeSgxThreadTest.ExtendedFeatureDisableFaultsEntryAndResumeBeforePublishingState",
                "X86ModeSgxThreadTest.IndirectMemoryBranchesRespectAddressAndNoTrackPrefixes",
            ]
        if (binary == "NeverDX64PagedExecutionTests" and
                (args.source / "unittests/translate/x86/X86ModeInterruptRouterKvmTests.inc").is_file()):
            names = names + [MODE + "OriginalPeerIpiAndDeviceInterruptsMatchKvm"]
        if binary == "NeverDX64PagedExecutionTests":
            cet_tests = args.source / "unittests/translate/x86/X86ModeSgxCETTests.inc"
            bitmap = "LegacyBitmapRestartsTheOriginalTargetWithOneAttempt"
            if cet_tests.is_file() and bitmap in cet_tests.read_text():
                names = names + ["X86ModeSgxThreadTest." + bitmap]
            if (args.source / "unittests/translate/x86/X86ModeSgxTrackingTests.inc").is_file():
                names = names + ["X86ModeSgxThreadTest.PagingWaitsForPriorEntriesAcrossEexitAndPeerIpi"]
            if (args.source / "unittests/translate/x86/X86ModeSgxMeasurementTests.inc").is_file():
                names = names + ["X86ModeSgxSupervisorTest.WideBuildAndLaunchUseTheBoundMeasurementFormat"]
            if (args.source / "unittests/translate/x86/X86ModeCETSupervisorTests.inc").is_file():
                names = names + list(CET_SOFTWARE + CET_KVM)
            if (args.source / "unittests/translate/x86/X86ModeCETSystemTests.inc").is_file():
                names = names + [CET_FAST_MODEL, CET_FAST_KVM]
            router_tests = args.source / "unittests/translate/x86/X86ModeInterruptRouterTests.inc"
            pin_test = "DevicePinsRouteSystemEdgesAndLevelArbitration"
            if router_tests.is_file() and pin_test in router_tests.read_text():
                names = names + ["X86InterruptRouterTest." + pin_test]
        expected_count += len(names)
        command = [args.build.resolve() / "bin" / binary, "--gtest_filter=" + ":".join(names),
                   "--gtest_output=xml:" + str(xml)]
        env = os.environ.copy()
        if binary == "NeverDX64ContinuationExportTests":
            exports = output / "vmrun-exports"
            exports.mkdir(exist_ok=True)
            env["NEVERD_ISA_REGRESSION_ARTIFACT_DIR"] = str(exports)
        with log.open("w") as stream:
            code = subprocess.run(command, cwd=args.source, env=env, stdout=stream,
                                  stderr=subprocess.STDOUT).returncode
        print(log.read_text(errors="replace"), flush=True)
        seen = set()
        if xml.is_file():
            for case in ET.parse(xml).iter("testcase"):
                name = case.get("classname") + "." + case.get("name")
                status = "failed" if case.find("failure") is not None else (
                    "skipped" if case.find("skipped") is not None else "passed")
                skip = case.find("skipped")
                reason = skip.get("message", "") if skip is not None else ""
                unavailable_oracle = status == "skipped" and (
                    (name == KVM_ORACLE and "KVM unavailable:" in reason) or
                    (name in (*CET_KVM, CET_FAST_KVM) and ("KVM CET shadow stack and IBT unavailable" in reason or
                                          "KVM unavailable:" in reason)) or
                    (name == MODE + "SoftwareSmmSaveMapAndEditedRsmMatchKvm" and
                     ("KVM SMM unavailable" in reason or "KVM unavailable:" in reason)) or
                    (name == MODE + "OriginalDeadlineMsrsAndPendingEdgesMatchKvm" and
                     ("KVM TSC-deadline timer unavailable" in reason or "KVM unavailable:" in reason))
                )
                row = {"name": name, "status": status}
                if unavailable_oracle:
                    row["reason"] = reason
                if status == "passed" and name in EXECUTION_COUNTS:
                    prop, expected = EXECUTION_COUNTS[name]
                    observed = {p.get("name"): p.get("value") for p in case.iter("property")}
                    if observed.get(prop) != str(expected):
                        raise ValueError(f"{name} recorded {prop}={observed.get(prop)}, expected {expected}")
                    row[prop] = expected
                    if (name == MODE + "SoftwareSmmSaveMapAndEditedRsmMatchKvm" and
                            "kvm_device_smi" in (args.source / "unittests/translate/x86/X86ModeSmmTests.inc").read_text()):
                        if observed.get("kvm_device_smi") != "1":
                            raise ValueError("Missing I/O APIC SMI / RSM comparison")
                        row["kvm_device_smi"] = 1
                report["cases"].append(row)
                failed |= (status != "passed" and not unavailable_oracle) or name in seen
                seen.add(name)
        failed |= bool(code) or seen != set(names)
        if seen != set(names):
            print("Missing cases:", sorted(set(names) - seen), flush=True)
    fixtures = Path(__file__).resolve().parents[1] / "neverd-vmrun-kvm/fixtures/manifest.json"
    guests = json.loads(fixtures.read_bytes())["guests"]
    report["vmrun_export_sha256"] = {}
    for route in ("high", "llvm"):
        export = output / "vmrun-exports" / f"svm-continuation-{route}.c"
        actual = hashlib.sha256(export.read_bytes()).hexdigest()
        if {g["source_sha256"] for g in guests if g["route"] == route} != {actual}:
            raise ValueError(f"{route} VMRUN export differs from the executed AMD fixtures")
        report["vmrun_export_sha256"][route] = actual
    report["passed"] = sum(case["status"] == "passed" for case in report["cases"])
    report["expected"] = expected_count
    report["hardware_skipped"] = sum(case["status"] == "skipped"
                                      for case in report["cases"])
    (output / "software.json").write_text(json.dumps(report, indent=2) + "\n")
    if summary := os.environ.get("GITHUB_STEP_SUMMARY"):
        with open(summary, "a") as stream:
            stream.write(f"NeverD software semantics at `{revision}`: "
                         f"**{report['passed']}/{report['expected']} passed**, "
                         f"{report['hardware_skipped']} explicit KVM skip.\n")
    return int(failed)

if __name__ == "__main__":
    raise SystemExit(main())

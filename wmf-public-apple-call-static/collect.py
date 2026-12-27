"""Public Apple SDK transport check. Never link or run the sample."""
from pathlib import Path
import hashlib
import json
import re
import subprocess

PROFILES = (('arm64-ios', 'iphoneos', 'arm64-apple-ios18.0'), ('arm64e-ios', 'iphoneos', 'arm64e-apple-ios18.0'), ('arm64-ios-simulator', 'iphonesimulator', 'arm64-apple-ios18.0-simulator'), ('x86_64-ios-simulator', 'iphonesimulator', 'x86_64-apple-ios18.0-simulator'), ('x86_64-macabi', 'macosx', 'x86_64-apple-ios18.0-macabi'))
MODES = (('ir', '.ll'), ('sil', '.sil'), ('assembly', '.s'), ('object', '.o'))
OPTIMIZATIONS = ('-O', '-Onone')
KINDS = ('iphoneos', 'iphonesimulator', 'macosx')
NEED = {
    "Foundation": [
        "_$sSo12NSOrderedSetC10FoundationE12arrayLiteralABypd_tcfC"
    ],
    "WidgetKit": [
        "_$s9WidgetKit0A6CenterCMa",
        "_$s9WidgetKit0A6CenterC6sharedACvgZ",
        "_$s9WidgetKit0A6CenterC18reloadAllTimelinesyyFTj"
    ],
    "libswiftDispatch": [
        "_$s8Dispatch0A8WorkItemC5flags5blockAcA0abC5FlagsV_yyXBtcfc",
        "_$sSo17OS_dispatch_queueC8DispatchE10asyncAfter8deadline7executeyAC0D4TimeV_AC0D8WorkItemCtF"
    ],
    "libswiftCore": [
        "_$ss27_stringCompareWithSmolCheck__9expectingSbs11_StringGutsV_ADs01_G16ComparisonResultOtF",
        "_$ss18_CocoaArrayWrapperVys12_SliceBufferVyyXlGSnySiGcig",
        "_$sSS9hasPrefixySbSSF"
    ],
    "UIKit": [
        "_$s10Foundation9IndexPathV5UIKitE4item7sectionACSi_SitcfC"
    ],
    "Combine": [
        "_$s7Combine9PublisherPAAE7receive2on7optionsAA10PublishersO9ReceiveOnVy_xqd__Gqd___16SchedulerOptionsQyd__SgtAA0I0Rd__lF"
    ],
    "TipKit": [
        "_$s6TipKit4TipsO9ParameterV12wrappedValuexvs",
        "_$s6TipKit4TipsO18InvalidationReasonOMa",
        "_$s6TipKit0A23UIPopoverViewControllerCMa",
        "_$s6TipKit0A0PAAE10invalidate6reasonyAA4TipsO18InvalidationReasonO_tF"
    ]
}
CLIENT = """import Foundation
import UIKit
import Dispatch
import Combine

// Public declarations only. No application entry or stored payloads.
#if canImport(WidgetKit)
import WidgetKit
@MainActor @inline(never)
public func freshWidgets() {
    WidgetCenter.shared.reloadAllTimelines()
}

@MainActor @inline(never)
public func centerType() -> Any.Type { WidgetCenter.self }

@MainActor @inline(never)
public func currentCenter() -> WidgetCenter { WidgetCenter.shared }

@MainActor @inline(never)
public func reload(_ center: WidgetCenter) { center.reloadAllTimelines() }

#endif

#if canImport(TipKit)
import TipKit
@MainActor @inline(never)
public func popoverClass() -> Any.Type { TipUIPopoverViewController.self }

@inline(never)
public func reasonMetadata() -> Any.Type { Tips.InvalidationReason.self }

@MainActor @inline(never)
public func dismissTip<T: Tip>(_ element: T, because reason: Tips.InvalidationReason) {
    element.invalidate(reason: reason)
}

@inline(never)
public func assignValue<T: Codable & Sendable>(_ option: inout Tips.Parameter<T>, _ value: T) {
    option.wrappedValue = value
}

#endif

@inline(never)
public func schedule<P: Publisher, S: Scheduler>(
    _ publisher: P, on scheduler: S, options: S.SchedulerOptions?
) -> Publishers.ReceiveOn<P, S> {
    publisher.receive(on: scheduler, options: options)
}

@inline(never)
public func wrap(_ flags: DispatchWorkItemFlags, _ work: @escaping @convention(block) () -> Void) -> DispatchWorkItem {
    DispatchWorkItem(flags: flags, block: work)
}

@inline(never)
public func enqueue(_ queue: DispatchQueue, _ deadline: DispatchTime, _ item: DispatchWorkItem) {
    queue.asyncAfter(deadline: deadline, execute: item)
}

@inline(never)
public func ordered(_ a: Any, _ b: Any) -> NSOrderedSet { [a, b] }

@inline(never)
public func position(_ item: Int, _ section: Int) -> IndexPath {
    IndexPath(item: item, section: section)
}

@inline(never)
public func addPosition(_ set: inout Set<IndexPath>, _ value: IndexPath) -> (Bool, IndexPath) {
    set.insert(value)
}

@inline(never)
public func slice(_ values: [AnyObject], _ range: Range<Int>) -> ArraySlice<AnyObject> {
    values[range]
}

@inline(never)
public func equals(_ lhs: String, _ rhs: String) -> Bool { lhs == rhs }

@inline(never)
public func starts(_ word: String, _ prefix: String) -> Bool { word.hasPrefix(prefix) }
"""


def digest(data):
    return hashlib.sha256(data).hexdigest()


def parse_exports(raw, names):
    """Extract whole symbol tokens from each named TAPI target group."""
    text = raw.decode('utf-8')
    labels = ('symbols', 'weak-symbols', 'weak-def-symbols', 'thread-local-symbols')
    def array(value):
        return [x.strip().strip("'\"") for x in value.replace('\n', ' ').split(',') if x.strip()]
    hits = []
    for doc in re.split(r'(?m)^---[^\n]*\n', text):
        path = re.search(r'(?m)^install-name:[ \t]*(.+)$', doc)
        if not path:
            continue
        install = path[1].strip().strip("'\"")
        for section in re.finditer(r'(?ms)^(exports|reexports):[ \t]*\n(.*?)(?=^\S|\Z)', doc):
            records = re.split(r'(?m)^[ \t]+-[ \t]+targets:[ \t]*', section[2])
            for body in records[1:]:
                platforms = re.match(r'\[([^\]]*)\]', body)
                if not platforms:
                    continue
                for line in re.finditer(r'(?m)^[ \t]+([-\w]+):[ \t]*\[([^\]]*)\]', body):
                    if line[1] not in labels:
                        continue
                    for token in array(line[2]):
                        if token in names:
                            hits.append(dict(symbol=token, install=install, targets=array(platforms[1]),
                                             section=section[1], kind=line[1]))
    return hits


def sdk_catalog(roots):
    # No system binaries are loaded, copied or run, and no SDK text is archived.
    rows = []
    for kind in KINDS:
        root = Path(roots[kind]).resolve()
        for module, names in NEED.items():
            if module.startswith('libswift'):
                part = Path('usr/lib/swift') / (module + '.tbd')
            else:
                part = Path('System/Library/Frameworks') / (module + '.framework') / (module + '.tbd')
            paths = [part]
            if kind == 'macosx':
                paths.insert(0, Path('System/iOSSupport') / part)
            for rel in paths:
                path = (root / rel).resolve()
                if root not in path.parents:
                    raise ValueError('external SDK link')
                row = dict(sdk=kind, module=module, path=str(rel), present=path.is_file())
                rows.append(row)
                if not row['present']:
                    continue
                if not 0 < path.stat().st_size <= 16 * 1024 * 1024:
                    raise ValueError('unexpected export size')
                raw = path.read_bytes()
                row.update(sha256=digest(raw), size=len(raw), matches=parse_exports(raw, names))
    return rows


def compile_only(profile, sdk, opt, mode, root):
    if profile not in PROFILES or opt not in OPTIMIZATIONS or mode not in dict(MODES):
        raise ValueError('unsupported compiler request')
    label, kind, target = profile
    path = root / (label + '-' + opt[1:] + dict(MODES)[mode])
    command = ['xcrun', 'swiftc', '-sdk', str(sdk), '-target', target,
               '-parse-as-library', '-swift-version', '5', '-module-name', 'AppleCallShapes', opt]
    if kind == 'macosx':
        support = Path(sdk) / 'System/iOSSupport'
        command += ['-F', str(support / 'System/Library/Frameworks'),
                    '-I', str(support / 'usr/lib/swift')]
    return command + ['-emit-' + mode, str(root / 'Client.swift'), '-o', str(path)]


def requests(roots, out):
    for profile in PROFILES:
        for opt in OPTIMIZATIONS:
            for mode, _ in MODES:
                yield compile_only(profile, roots[profile[1]], opt, mode, out)


def allowed(cmd, roots, out):
    if cmd == ['xcrun', 'swiftc', '--version']:
        return True
    if cmd in (['xcrun', '--sdk', kind, '--show-sdk-path'] for kind in KINDS):
        return True
    return sorted(roots) == sorted(KINDS) and any(cmd == c for c in requests(roots, out))


def collect(out, runner=subprocess.run):
    out = Path(out).resolve()
    out.mkdir(parents=True, exist_ok=False)
    client = out / 'Client.swift'
    client.write_text(CLIENT)
    trace, files, roots = [], [], {}
    result = dict(passed=False, static_only=True, linked=False, ran_client=False, simulator=False,
                  ran_provider=False, source=digest(client.read_bytes()), commands=trace, files=files,
                  exports=[], no_binding_conclusion=True)
    def run(argv):
        if not allowed(argv, roots, out):
            raise ValueError('command outside static matrix')
        p = runner(argv, capture_output=True, text=True, check=False)
        trace.append(dict(argv=argv, status=p.returncode))
        if p.stderr:
            (out / ('stderr-%02d.txt' % len(trace))).write_text(p.stderr)
        if p.returncode:
            raise RuntimeError('compiler or SDK request %d failed' % len(trace))
        return p.stdout.strip()
    try:
        result['version'] = run(['xcrun', 'swiftc', '--version'])
        for kind in KINDS:
            sdk = Path(run(['xcrun', '--sdk', kind, '--show-sdk-path']))
            if not sdk.is_absolute() or not sdk.is_dir():
                raise ValueError('invalid SDK')
            roots[kind] = sdk.resolve()
        result['sdks'] = {k: str(p) for k, p in roots.items()}
        result['exports'] = sdk_catalog(roots)
        for cmd in requests(roots, out):
            if digest(client.read_bytes()) != result['source']:
                raise ValueError('source changed')
            run(cmd)
            path = Path(cmd[-1])
            if not path.is_file() or not path.stat().st_size:
                raise ValueError('missing compiler output')
            files.append(dict(name=path.name, size=path.stat().st_size, sha256=digest(path.read_bytes())))
        if len(files) != 40 or len(trace) != 44:
            raise ValueError('incomplete compiler matrix')
        result['passed'] = True
        return result
    finally:
        (out / 'result.json').write_text(json.dumps(result, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    collect(Path('apple-static-results'))

"""Only emit static representations of an independently authored Swift client."""
from pathlib import Path
import hashlib
import json
import subprocess
PROFILES = (
    ('arm64-ios', 'iphoneos', 'arm64-apple-ios18.0'),
    ('arm64e-ios', 'iphoneos', 'arm64e-apple-ios18.0'),
    ('arm64-macabi', 'macosx', 'arm64-apple-ios18.0-macabi'),
    ('x86_64-macabi', 'macosx', 'x86_64-apple-ios18.0-macabi'),
)
MODES = (('ir', '.ll'), ('sil', '.sil'), ('assembly', '.s'))
OPTIMIZATIONS = ('-O', '-Osize', '-O-coverage')
KINDS = ('iphoneos', 'macosx')
CLIENT = """// Standalone format samples. No entry point and no calls from a driver.
import Foundation

@inline(never)
public func compareDates(_ first: Date, _ second: Date) -> ComparisonResult {
    first.compare(second)
}

@inline(never)
public func reverseCode(_ first: Date, _ second: Date) -> Int {
    second.compare(first).rawValue
}

@inline(never)
public func sameInstant(_ first: Date, _ second: Date) -> Bool {
    first.compare(second) == .orderedSame
}

@inline(never)
public func earlier(_ first: Date, _ second: Date) -> Bool {
    first.compare(second) == .orderedAscending
}

@inline(never)
public func byOperator(_ first: Date, _ second: Date) -> Bool {
    first > second
}

@inline(never)
public func compareIntervals(_ first: DateInterval, _ second: DateInterval) -> ComparisonResult {
    first.compare(second)
}

@inline(never)
public func compareBox(_ first: NSDate, _ second: Date) -> ComparisonResult {
    first.compare(second)
}

@inline(never)
public func laterExpiry(_ lhs: NSUserActivity, _ rhs: NSUserActivity) -> Bool {
    guard let first = lhs.expirationDate else { return false }
    guard let second = rhs.expirationDate else { return true }
    return first.compare(second) == .orderedDescending
}

public final class Index {
    @inline(never)
    public func orderExpiry(_ values: Set<NSUserActivity>) throws -> ContiguousArray<NSUserActivity> {
        var rows = ContiguousArray(values)
        rows.sort { lhs, rhs in
            guard let first = lhs.expirationDate else { return false }
            guard let second = rhs.expirationDate else { return true }
            return first.compare(second) == .orderedDescending
        }
        return rows
    }
}

@inline(never)
public func withDirection(_ rows: inout ContiguousArray<NSUserActivity>, _ ascending: Bool) {
    rows.sort { lhs, rhs in
        guard let first = lhs.expirationDate else { return false }
        guard let second = rhs.expirationDate else { return true }
        return first.compare(second) == (ascending ? .orderedAscending : .orderedDescending)
    }
}

extension NSUserActivity {
    @inline(never)
    public func alternateExpiry() {
        if expirationDate == nil {
            expirationDate = Date()
        } else {
            expirationDate = nil
        }
    }
}

@inline(never)
public func applyExpiry(_ item: NSUserActivity) {
    item.alternateExpiry()
}
"""
def digest(data):
    return hashlib.sha256(data).hexdigest()

def compile_only(profile, sdk, opt, mode, root):
    if profile not in PROFILES or opt not in OPTIMIZATIONS or mode not in dict(MODES):
        raise ValueError('unsupported compiler request')
    label, kind, target = profile
    path = root / (label + '-' + opt[1:] + dict(MODES)[mode])
    flags = ['-O', '-profile-generate', '-profile-coverage-mapping'] if opt == '-O-coverage' else [opt]
    command = ['xcrun', 'swiftc', '-sdk', str(sdk), '-target', target,
               '-parse-as-library', '-whole-module-optimization', '-swift-version', '5',
               '-module-name', 'RecordSample', *flags]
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
        for cmd in requests(roots, out):
            if digest(client.read_bytes()) != result['source']:
                raise ValueError('source changed')
            run(cmd)
            path = Path(cmd[-1])
            if not path.is_file() or path.is_symlink() or not path.stat().st_size:
                raise ValueError('missing compiler output')
            files.append(dict(name=path.name, size=path.stat().st_size, sha256=digest(path.read_bytes())))
        if len(files) != 36 or len(trace) != 39:
            raise ValueError('incomplete compiler matrix')
        result['passed'] = True
        return result
    finally:
        (out / 'result.json').write_text(json.dumps(result, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    collect(Path('apple-static-results'))

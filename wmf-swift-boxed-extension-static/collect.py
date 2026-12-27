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
CLIENT = """// Standalone ABI sample. No executable or data store.
import CoreData

extension NSManagedObjectContext {
    @inline(never)
    public func sampleRow<T: NSManagedObject>(
        section first: String, item value: Any, column last: String
    ) -> T? {
        if first != last && name != first { return nil }
        return value as? T
    }

    @inline(never)
    public func sampleFallback<T: NSManagedObject>(
        section first: String, item value: Any, column last: String
    ) -> T? {
        if let row: T = sampleRow(section: first, item: value, column: last) {
            return row
        }
        guard name == last else { return nil }
        return value as? T
    }

    // A concrete result has no generic requirement or specialization pass.
    @inline(never)
    public func sampleConcrete(
        section first: String, item value: Any, column last: String
    ) -> NSManagedObject? {
        guard first == last || name == last else { return nil }
        return value as? NSManagedObject
    }

    // A distinct argument list: the payload is a direct reference, not Any.
    @inline(never)
    public func sampleDirect<T: NSManagedObject>(
        section first: String, item value: NSManagedObject, column last: String
    ) -> T? {
        guard first == last || name == first else { return nil }
        return value as? T
    }

    // Equal machine widths alone do not identify a borrow versus inout.
    @inline(never)
    public func sampleMutation<T: NSManagedObject>(
        section first: String, item value: inout Any, column last: String
    ) -> T? {
        let prior = value as? T
        value = name == first ? last : first
        return prior
    }
}

@inline(never)
public func bySection(
    _ context: NSManagedObjectContext, _ a: String, _ v: Any, _ b: String
) -> NSManagedObject? {
    context.sampleRow(section: a, item: v, column: b)
}

@inline(never)
public func byFallback(
    _ context: NSManagedObjectContext, _ a: String, _ v: Any, _ b: String
) -> NSManagedObject? {
    context.sampleFallback(section: a, item: v, column: b)
}

@inline(never)
public func byReference(
    _ context: NSManagedObjectContext, _ a: String, _ v: NSManagedObject, _ b: String
) -> NSManagedObject? {
    context.sampleDirect(section: a, item: v, column: b)
}

@inline(never)
public func byMutation(
    _ context: NSManagedObjectContext, _ a: String, _ v: inout Any, _ b: String
) -> NSManagedObject? {
    context.sampleMutation(section: a, item: &v, column: b)
}

@inline(never)
public func boxedString(
    _ context: NSManagedObjectContext, _ a: String, _ v: String, _ b: String
) -> NSManagedObject? {
    context.sampleFallback(section: a, item: v, column: b)
}

@inline(never)
public func boxedReference(
    _ context: NSManagedObjectContext, _ a: String, _ v: NSManagedObject, _ b: String
) -> NSManagedObject? {
    context.sampleRow(section: a, item: v, column: b)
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
               '-module-name', 'ParcelSample', *flags]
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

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
CLIENT = """// Library only. Keep the receiver, captured observer and callback observable.
public final class Sheet {
    public init() {}
}

public final class Stamp {
    public init() {}
}

public final class Press {
    public typealias Reply = (Result<Sheet, Error>) -> Void
    public let sheet = Sheet()
    public var first: String?
    public var second: String?
    public var seal: Stamp?
    public var enabled = false
    public var total = 0
    public var pending: Reply?
    public init() {}

    @inline(never) public func printSheet(
        _ choice: Bool, _ a: String?, _ b: String?, _ stamp: Stamp?,
        _ finished: @escaping Reply
    ) {
        enabled = choice
        first = a
        second = b
        seal = stamp
        finished(.success(sheet))
    }

    @inline(never) public func count(_ result: Result<Sheet, Error>) {
        if case .success(let value) = result, value === sheet {
            total &+= 1
        }
    }

    // A forwarding call carries the original function/context pair.
    @inline(never) public func forward(_ choice: Bool, _ finished: @escaping Reply) {
        printSheet(choice, second, first, seal, finished)
    }

    // Same class but two independent objects. No argument is a constant.
    @inline(never) public func separate(
        _ press: Press, _ choice: Bool, _ finished: @escaping Reply
    ) {
        press.printSheet(choice, first, second, seal) { result in
            self.count(result)
            finished(result)
        }
    }

    // The receiver and captured observer can also coincide.
    @inline(never) public func together(_ choice: Bool, _ finished: @escaping Reply) {
        printSheet(choice, first, second, seal) { result in
            self.count(result)
            finished(result)
        }
    }

    // No function pair in this capture.
    @inline(never) public func single(_ press: Press, _ choice: Bool) {
        press.printSheet(choice, first, second, seal) { result in
            self.count(result)
        }
    }

    @inline(never) public func remember(
        _ choice: Bool, _ a: String?, _ b: String?, _ stamp: Stamp?,
        _ finished: @escaping Reply
    ) {
        enabled = choice
        first = a
        second = b
        seal = stamp
        pending = finished
    }

    // Escaping to a stored property must remain distinct from immediate use.
    @inline(never) public func deferred(
        _ press: Press, _ choice: Bool, _ finished: @escaping Reply
    ) {
        press.remember(choice, first, second, seal) { result in
            self.count(result)
            finished(result)
        }
    }
}

@inline(never) public func extendStrings(
    _ values: inout ContiguousArray<String>, _ text: String, _ requested: Int
) {
    values.reserveCapacity(requested)
    values.append(text)
}

@inline(never) public func extendValues(
    _ values: inout ContiguousArray<Any>, _ value: Any, _ requested: Int
) {
    values.reserveCapacity(requested)
    values.append(value)
}

@inline(never) public func makeStrings(_ input: [String]) -> ContiguousArray<String> {
    var output = ContiguousArray<String>()
    output.reserveCapacity(input.count)
    for item in input {
        output.append(item)
    }
    return output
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
               '-module-name', 'PressSample', *flags]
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

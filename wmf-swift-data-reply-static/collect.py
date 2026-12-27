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
CLIENT = """// Standalone value and closure transport. No entry point, driver or requests.
import Foundation

public final class Card {
    public init() {}
}

open class Shelf {
    public init() {}

    @inline(never)
    open func accept(_ bytes: Data, _ info: URLResponse, _ key: URL) -> Card? {
        nil
    }

    @inline(never)
    open func miss(_ key: URL) -> Error? {
        nil
    }

    @inline(never)
    open func omit(_ info: URLResponse) -> Bool {
        false
    }

    @inline(never)
    open func record(_ key: URL, _ weight: Float,
                     _ failure: @escaping (Error) -> Void,
                     _ reply: @escaping (Data, URLResponse) -> Void) -> String? {
        nil
    }

    @inline(never)
    open func attach(_ key: URL?, _ weight: Float,
                     _ failure: @escaping (Error) -> Void,
                     _ success: @escaping (Card) -> Void) -> String? {
        guard let selected = key else { return nil }
        return record(selected, weight, failure) { bytes, info in
            if self.omit(info) { return }
            deliver(bytes, info, self, failure, selected, success)
        }
    }

    @inline(never)
    open func grouped(_ key: URL?, _ weight: Float,
                      _ failure: @escaping (Error) -> Void,
                      _ success: @escaping (Card) -> Void) -> String? {
        guard let selected = key else { return nil }
        return record(selected, weight, failure) { bytes, info in
            if self.omit(info) { return }
            alternate(bytes, info, self, success, selected, failure)
        }
    }
}

@inline(never)
public func deliver(_ bytes: Data, _ info: URLResponse, _ shelf: Shelf,
                    _ failure: @escaping (Error) -> Void, _ key: URL,
                    _ success: @escaping (Card) -> Void) {
    if let card = shelf.accept(bytes, info, key) {
        success(card)
    } else if let error = shelf.miss(key) {
        failure(error)
    }
}

@inline(never)
public func alternate(_ bytes: Data, _ info: URLResponse, _ shelf: Shelf,
                      _ success: @escaping (Card) -> Void, _ key: URL,
                      _ failure: @escaping (Error) -> Void) {
    deliver(bytes, info, shelf, failure, key, success)
}

@inline(never)
public func makeReply(_ shelf: Shelf, _ failure: @escaping (Error) -> Void,
                      _ key: URL, _ success: @escaping (Card) -> Void)
    -> (Data, URLResponse) -> Void {
    return { bytes, info in
        if shelf.omit(info) { return }
        deliver(bytes, info, shelf, failure, key, success)
    }
}

@inline(never)
public func project(_ bytes: Data, _ info: URLResponse,
                    _ reply: @escaping (Data, URLResponse) -> Void) {
    reply(bytes, info)
}

@inline(never)
public func direct(_ bytes: Data, _ info: URLResponse, _ shelf: Shelf,
                   _ failure: @escaping (Error) -> Void, _ key: URL,
                   _ success: @escaping (Card) -> Void) {
    deliver(bytes, info, shelf, failure, key, success)
}

@inline(never)
public func relay(_ shelf: Shelf, _ key: URL?, _ weight: Float,
                  _ failure: @escaping (Error) -> Void,
                  _ success: @escaping (Card) -> Void) -> String? {
    shelf.attach(key, weight, failure, success)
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

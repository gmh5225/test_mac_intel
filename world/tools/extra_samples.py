"""Read complete pinned .text sections without extracting paths or running samples."""
import ast, hashlib, io, json, lzma, re, struct, subprocess, tarfile
from pathlib import Path

def digest(b):
    return hashlib.sha256(b).hexdigest()

# The reference fetcher has a top-level main; take only its three parsers.
astree = ast.parse(Path('tools/fetch_samples.py').read_bytes())
astree.body = [s for s in astree.body if isinstance(s, ast.FunctionDef)
               and s.name in ('ar_members', 'data_tar', 'text')]
assert len(astree.body) == 3
exec(compile(astree, 'parsers', 'exec'))

source = Path('tools/extra-inputs.json').read_bytes()
assert digest(source) == '6601ecc35e3ddc387902644cdd2fdaed245f6cac659acc7f9d9920c4b56918ba'
expected = json.loads(Path('tools/arch_expected.json').read_bytes())
scan = json.loads(source)
assert len(expected) == len(scan) == len(set(expected.values())) == 19
mapping = {'amd64':'x64', 'i386':'x32'}
machines = {'amd64':62, 'i386':3, 'arm64':183, 'armel':40, 'armhf':40, 'ppc64el':21, 'riscv64':243}
manifest = {}
for row in scan:
    k, url, a = row['name'], row['url'], row['arch']
    assert re.fullmatch('[a-z0-9]+-[a-z0-9]+', k) and k.startswith(a + '-') and k not in manifest
    assert url.startswith('https://deb.debian.org/debian/pool/main/')
    data = subprocess.check_output(['curl','-fsSL','--proto','=https','--retry','3',
                                    '--max-time','120','--max-filesize','20000000',url])
    assert digest(data) == row['package_sha256'], k
    with data_tar(data) as archive:
        entry, = [f for f in archive if f.isfile() and f.name == row['member']]
        binary = archive.extractfile(entry).read()
    assert binary[4] == (1 if a in ('i386','armel','armhf') else 2)
    assert int.from_bytes(binary[18:20], 'little') == machines[a]
    addr, section = text(binary)
    assert addr == row['address'] and len(section) == row['bytes']
    assert digest(section) == expected[k] == row['text_sha256']
    manifest[k] = [mapping.get(a,a), len(section), digest(section)]
    with (Path('samples') / (k + '.text')).open('xb') as out:
        out.write(section)
    print(k, len(data), digest(data), len(section), digest(section), flush=True)
    del data, binary, section
assert set(manifest) == set(expected)
Path('evidence/extra.json').write_text(json.dumps(manifest, indent=2, sort_keys=True)+'\n')
Path('evidence/holdout.json').write_bytes(source)

"""Build frozen PE32 SIMD extents from VideoLAN's matching binary and symbols."""

from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import re
import shutil
import struct
import subprocess as sp
import zlib

BINARIES = "https://download.videolan.org/pub/videolan/vlc/3.0.21/win32/vlc-3.0.21-win32.7z"
SYMBOLS = BINARIES.replace("win32.7z", "win32-debugsym.7z")
BIN_SHA = "77b2a79c4baf0dcc7c453f74f29fbdb55d42c790d277b5f9e0dbed0f3abc0131"
SYMBOL_SHA = "6c896e717e5c15e6ebe39a598d1b6d787d7724b5482ad07532c0d670d2226f67"
LIBRARIES = {
    "avcodec": "vlc-3.0.21/plugins/codec/libavcodec_plugin.dll",
    "x264": "vlc-3.0.21/plugins/codec/libx264_plugin.dll",
    "swscale": "vlc-3.0.21/plugins/video_chroma/libswscale_plugin.dll",
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def retrieve(directory, url, expected):
    out = directory / url.rsplit('/', 1)[1]
    sp.run(['curl', '-fsSL', '--retry', '4', '--retry-all-errors', '--max-time', '180', url, '-o', out], check=True)
    assert sha(out.read_bytes()) == expected
    return out


def archived_file(package, name):
    extractor = shutil.which('7zz') or shutil.which('7z')
    assert extractor
    return sp.check_output([extractor,'x',package,'-so',name])


def image(pe):
    head, = struct.unpack_from('<I', pe, 0x3c)
    machine, count, _, symbols, entries, optional, _ = struct.unpack_from('<HHIIIHH', pe, head+4)
    base, = struct.unpack_from('<I', pe, head+24+28)
    assert pe[head:head+4] == b'PE\0\0' and machine == 0x14c
    assert pe[head+24:head+26] == b'\x0b\x01'
    sections = {}
    for i in range(count):
        cursor = head + 24 + optional + 40 * i
        name = pe[cursor:cursor+8].split(b'\0',1)[0].decode()
        if name.startswith('/') and symbols:
            start = symbols + 18 * entries + int(name[1:])
            name = pe[start:pe.index(b'\0',start)].decode()
        extent, rva, size, offset = struct.unpack_from('<IIII', pe, cursor+8)
        sections[name] = (base+rva, extent, pe[offset:offset+min(size,extent)])
    return sections


def candidates(dbg, text):
    nm = shutil.which('llvm-nm') or shutil.which('llvm-nm-18')
    if not nm and Path('/opt/homebrew/opt/llvm/bin/llvm-nm').is_file():
        nm = '/opt/homebrew/opt/llvm/bin/llvm-nm'
    assert nm
    out = sp.check_output([nm,'--defined-only','-S','--format=posix',dbg],text=True)
    start, extent, _ = text
    symbols = {}
    for line in out.splitlines():
        cols=line.split()
        if len(cols) == 4 and cols[1] in ('T','t'):
            address, size = (int(x,16) for x in cols[2:])
            if start <= address < start + extent:
                symbols.setdefault(address,[]).append((cols[0],size))
    positions = sorted(symbols) + [start+extent]
    chosen = dict(sse2=[],avx2=[])
    for at, end in zip(positions,positions[1:]):
        for name,size in sorted(symbols[at]):
            match=re.fullmatch(r'_(?:ff|x264_8)_.+_(sse2|avx2)', name)
            length = min(size or end-at,end-at)
            if match and 12 <= length <= 8192:
                chosen[match.group(1)].append([at-start,length,name])
                break
    out={}
    for info,wanted in chosen.items():
        if len(wanted) > 60:
            wanted = [wanted[i * len(wanted) // 60] for i in range(60)]
        if wanted:
            out[info]=wanted
    return out


def cases(directory, frozen=None):
    package=retrieve(directory,BINARIES,BIN_SHA)
    symbols=retrieve(directory,SYMBOLS,SYMBOL_SHA) if frozen is None else None
    output={}
    report={}
    for label,name in LIBRARIES.items():
        binary=archived_file(package,name)
        exe=image(binary)
        address, extent, bytecode = exe['.text']
        assert len(bytecode)==extent
        if not frozen:
            debug_name='symbols-3.0.21/'+Path(name).name+'.dbg'
            debug=archived_file(symbols,debug_name)
            dbg=image(debug)
            assert exe['.text'][:2] == dbg['.text'][:2]
            if '.gnu_debuglink' in exe:
                info=exe['.gnu_debuglink'][2]
                end=info.index(b'\0')
                assert info[:end].decode()==Path(debug_name).name
                assert struct.unpack_from('<I',info,(end+4)&~3)[0] == zlib.crc32(debug)
            else:
                assert '.buildid' in exe and exe['.buildid'][2] == dbg['.buildid'][2]
            symbol_file=directory/('sym-'+label+'.dbg')
            symbol_file.write_bytes(debug)
            shapes=candidates(symbol_file,exe['.text'])
            symbol_file.unlink()
            symbol_hash=sha(debug)
        else:
            shapes={key.rsplit('-',1)[-1]:spec['rows'] for key,spec in frozen.items()
                    if key.startswith('vlc-'+label+'-')}
            symbol_hash=next(v['symbols'] for k,v in frozen.items() if k.startswith('vlc-'+label+'-'))
        for kind,rows in shapes.items():
            case='vlc-'+label+'-'+kind
            text=bytearray()
            index=[]
            last=0
            for offset,length,symbol in rows:
                assert 0 <= last <= offset < extent and offset+length <= extent
                index.append(f'{len(text)} {length} {address+offset}\n')
                text.extend(bytecode[offset:offset+length]);last=offset+length
            bin_path=directory/(case+'.text')
            index_path=directory/(case+'.tsv')
            bin_path.write_bytes(text)
            index_path.write_text(''.join(index))
            output[case]=(bin_path,index_path,'32')
            report[case]=dict(rows=rows,binary=sha(binary),symbols=symbol_hash,bytes=len(text),
                              text=sha(text),index=sha(index_path.read_bytes()))
    package.unlink()
    if symbols is not None:
        symbols.unlink()
    if frozen is not None:
        assert report == frozen
    return output,report


if __name__ == '__main__':
    path=Path(__file__).resolve().parent
    with TemporaryDirectory(dir=path,prefix='vlc-frozen-extents-') as work:
        _, report=cases(Path(work))
        for name,spec in report.items():
            print(name,len(spec['rows']),spec['bytes'],flush=True)
        assert len(report) >= 4
    assert not Path(work).exists()
    (path/'extents.json').write_text(json.dumps(report,indent=2)+'\n')

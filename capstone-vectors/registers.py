from pathlib import Path
import subprocess

def verify_registers(w,save):
    data=bytearray();spans=[];families={}
    def add(family,code,truncate=False):
        offset=len(data);data.extend(code)
        sizes=range(1,len(code)+1) if truncate else (len(code),)
        for size in sizes:
            ip=(0xfffffff0+size*13+offset) & 0xffffffffffffffff
            spans.append((offset,size,ip))
            families[family]=families.get(family,0)+1
    pad=bytes.fromhex('849ad9cebff712')
    for op in [*range(0x40,0x60),*range(0x90,0x98),*range(0xb0,0xc0)]:
        for prefix in [b'',*[bytes([x]) for x in range(0x40,0x50)],b'\x66',b'\x67',b'\x66\x48',b'\x48\x66',b'\x41\x49',b'\xf0',b'\xf2',b'\xf3']:
            n=(1 if op<0xb8 else 8) if op>=0xb0 else 0
            add('opcode-register',prefix+bytes([op])+(b'\x93'+pad)[:n],True)
    for op in range(0xc8,0xd0):
        for prefix in [b'',b'\x66',*[bytes([x]) for x in range(0x40,0x50)]]:
            add('bswap',prefix+b'\x0f'+bytes([op]),True)
    tails=[bytes.fromhex(x) for x in ('00','03','29','33','39','8a','8b','88','89','8c','8e','8d','63','69','0f44','0faf','0f20','0f21','0f22','0f23','0f28','0f7f','0fb6','0fc1')]
    for opcode in tails:
        for prefix in [b'',b'\x44',b'\x4d',b'\x66',b'\x67']:
            for modrm in range(256):
                code=prefix+opcode+bytes([modrm])
                # Include all address lengths, SIB forms, and immediates as trailing data.
                add('modrm',code+bytes([(modrm*19+13)&255])+pad)
                if modrm in (0,4,0x25,0x45,0x84,0xb4,0xc0,0xff):add('modrm-truncated',code,True)
    for payload in range(256):
        for op in (0x54,0x5f,0xb0,0xbf,0x01,0x8b,0x20,0x21,0x88,0xc9):
            for modrm in (0x04,0xc7,0xfb):
                add('rex2',bytes([0xd5,payload,op,modrm])+pad,payload in (0,8,0x44,0xf0,0xff))
    for ext in (bytes.fromhex(x) for x in ('c5f8','c579','c4e179','c4e27d',
            '62f17c08','62f17c48','62f17c58','62e57c18','62957c0c','8fe878')):
        for op in (0x10,0x28,0x58,0x77,0x6f,0x7f,0x90,0xae,0xff):
            for modrm in (0x04,0x45,0x84,0xbf,0xc0,0xd7,0xfc):
                add('extended',ext+bytes([op,modrm])+pad,True)
    for lead in (0xf0,0xf2,0xf3,0x66,0x67,0x4c,0x49):
        for length in (12,13,14,15,16):
            add('length',bytes([lead])*length+b'\x8b\xd7',True)
    raw=w/'register-input.bin';raw.write_bytes(data)
    extents=w/'register-ips.tsv';extents.write_text(''.join('%d %d %d\n'%row for row in spans))
    rows={}
    for bits in (16,32,64):
        for route in ('public','fixed'):
            for tag in ('lane','word'):
                output=subprocess.check_output([w/('records-'+route),w/'base.so',w/(tag+'.so'),raw,extents,str(bits)],text=True)
                seq=[list(map(int,q.split()))for q in output.splitlines()]
                assert len(seq)==4 and all(pair==seq[0] for pair in seq) and min(seq[0])>0
                rows[f'{bits}/{route}/{tag}']=seq
    save('register-records',dict(families=families,extents=len(spans),counts=rows,bytes=len(data)))

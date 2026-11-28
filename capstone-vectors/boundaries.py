import json,subprocess as sp
def verify_ranges(w,save):
    cases=[];data=bytearray()
    opcodes=[(bytes([o]),1) for o in [0xeb,*range(0x70,0x80)]]+[(bytes([o]),4)for o in (0xe8,0xe9)]+[(bytes([0x0f,o]),4)for o in range(0x80,0x90)]
    for prefix,width in opcodes:
        limit=1<<(8*width-1)
        for delta in [-limit,-1,0,1,limit-1]:
            blob=prefix+delta.to_bytes(width,'little',signed=True);off=len(data);data.extend(blob)
            for target in [0,1,9,10,14,15,16,17,255,256,4095,4096,65535,65536,0xfffff,0x100000,0xffffff,0x1000000,0xfffffff,0x10000000,0x7fffffff,0x80000000,0xffffffff,0x100000000,0x12345678abcdef12,0xffffffffffffffff]:
                address=(target-len(blob)-delta)&((1<<64)-1)
                cases.append((off,len(blob),address))
            for available in range(1,len(blob)):cases.append((off,available,0x100000000))
    code=w/'branch-cases.bin';code.write_bytes(data);spans=w/'branch-ips.txt';spans.write_text(''.join('%d %d %d\n'%row for row in cases))
    out={}
    for bits in (32,64):
        for route in ('public','fixed'):
            for tag in ('lane','word'):
                seq=[list(map(int,row.split()))for row in sp.check_output([w/('records-'+route),w/'base.so',w/(tag+'.so'),code,spans,str(bits)],text=True).splitlines()]
                assert len(seq)==4 and all(z==seq[0]for z in seq) and min(seq[0])>0
                out[f'{bits}/{route}/{tag}']=seq
    save('branch-records',dict(extents=len(cases),opcodes=len(opcodes),counts=out))

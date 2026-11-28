"""Compare two complete register-access traces. Restrict changes to the implicit string destination."""
def audit(previous, current, data, expected, syntaxes):
    assert len(previous)==len(current)==3584*2*syntaxes
    enc=[bytes.fromhex(line.split()[2].decode()) for line in data.splitlines()]
    changed=reads=writes=inputs=0;indices=set()
    for pos,(old,new) in enumerate(zip(previous,current)):
        i,a,t,size,identifier,ops,name,rr,ww,dup=new
        assert (i,a,t)==(pos//(2*syntaxes),pos//2%syntaxes,pos%2) and size==len(enc[i]) and identifier
        if enc[i][-1] not in (0x6c,0x6d,0xaa,0xab,0xae,0xaf):
            assert new==old,(i,old,new)
            continue
        inputs+=1
        assert new[:7]==old[:7] and dup==old[-1]
        mask=0x38  # DI, EDI, RDI in the independent string-access trace
        want=expected[i][0]&mask
        assert want and not(want & (want-1))
        assert rr==(old[7]&~mask)|want and ww==(old[8]&~mask)|want,(i,old,new,want)
        if new!=old:changed+=1;indices.add(i)
        reads+=rr!=old[7];writes+=ww!=old[8]
    assert inputs>0 and reads>0 and writes>0 and changed>0
    return dict(count=3584,checks=len(current),destination_records=inputs,corrected=changed,corrected_encodings=len(indices),read_masks=reads,write_masks=writes)


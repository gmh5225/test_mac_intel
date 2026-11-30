def check_images(reports,prior,load):
    for pf in ('mixed','static','shared'):
        base=reports['base'][pf];uniform=reports['uniform'][pf];scoped=reports['scoped'][pf]
        before=load(pf,'base');after=load(pf,'uniform');ordered=load(pf,'scoped')
        assert before==after and scoped['objects']==uniform['objects']
        i=before.index('RISCVInstPrinter.c.o');assert before[i+1]=='RISCVMapping.c.o'
        if pf=='mixed':
            assert ordered==before[:i]+before[i:i+2][::-1]+before[i+2:]
            for now,old in [(base,prior['base'][pf]),(uniform,prior['scoped'][pf])]:
                a,b=now['objects'],old['objects']
                delta={k for k in a.keys()|b.keys() if a.get(k)!=b.get(k)}
                assert all(k.startswith('X86') for k in delta),delta
        else:
            assert ordered==before and base==prior['base'][pf] and scoped==uniform==prior['scoped'][pf]
        a,b=base['objects'],uniform['objects'];delta={k for k in a.keys()|b.keys() if a.get(k)!=b.get(k)}
        assert delta=={'RISCVInstPrinter.c.o','RISCVMapping.c.o'},(pf,delta)

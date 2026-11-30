def check_images(reports,prior,load):
    for st in ('base','uniform'):
        assert reports[st]==prior[st]
    for pf in ('mixed','static','shared'):
        assert load(pf,'base')==load(pf,'uniform')==load(pf,'scoped')
        a,b=[reports[st][pf]['objects'] for st in ('uniform','scoped')]
        assert a.keys()==b.keys() and {k for k in a if a[k]!=b[k]}=={'RISCVInstPrinter.c.o'}

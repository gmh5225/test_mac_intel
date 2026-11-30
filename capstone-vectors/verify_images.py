def check_images(reports,prior,load):
    assert reports['base']==prior['base'] and reports['uniform']==prior['uniform']
    for pf in ('mixed','static','shared'):
        u=reports['uniform'][pf];s=reports['scoped'][pf]
        assert load(pf,'uniform')==load(pf,'scoped')
        if pf=='mixed':
            assert s['objects']==prior['mixed'],[(k,h)for k,h in s['objects'].items()if h!=prior['mixed'].get(k)]
            assert s['binary']!=u['binary']
        else:
            assert s==u

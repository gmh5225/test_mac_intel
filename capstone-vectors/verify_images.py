def check_images(reports,prior,load):
    for pf in ('mixed','static','shared'):
        assert load(pf,'base')==load(pf,'uniform')==load(pf,'scoped')
        for st in reports:
            observed=reports[st][pf];expected=prior[st][pf]
            assert observed==expected,(pf,st,[k for k in observed['objects'] if observed['objects'][k]!=expected['objects'].get(k)])

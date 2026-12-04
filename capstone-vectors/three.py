from pathlib import Path
import hashlib,json,platform,shutil,subprocess as sp
from public_clients import link
from writer_layout import capture
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    src=rd(r/'source.json');measured=rd(r/'matched-api.json');host=platform.machine();assert host=='x86_64'
    images={}
    for tag in ('base','entry','records'):
        if tag=='records':
            f=r/'entry.patch';assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            get('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree'];archive=sha(lib)
        assert archive==measured['entry' if tag=='records' else 'base']['archive']
        link(r,w,base,lib,flags,tag,save)
        img=images[tag]=dict(archive=archive,program=sha(w/('api-'+tag)),source=src[tag]['commit'])
        if tag!='entry':assert img['program']==measured['entry' if tag=='records' else 'base']['api']
        if tag=='entry':
            assert img['archive']==images['base']['archive'] and img['program']!=images['base']['program']
            shutil.copyfile(w/'base.so',w/'entry.so')
        else:
            get('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    link(r,w,base,lib,flags,'forced-records',save)
    save('candidate-force-control',dict(image=sha(w/'api-forced-records'),normal=images['records']['program'],layout=capture(w/'api-forced-records')))
    from public_samples import check_public
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,source=src,images=images,iced=m['iced_revision'],host=host))


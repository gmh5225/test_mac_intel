from pathlib import Path
import subprocess as sp
r=Path(__file__).resolve().parent;d=lambda n:next(r.parent.glob(f'round{n}-*'))
jobs=[]
for old,new in [(6083,6091),(6086,6092),(6090,6093)]:
    sp.run(['python3','-B',r/'replay.py',str(old)],check=True)
    with (d(new)/'collect.log').open('w')as f:
        jobs.append(sp.Popen(['python3','-B',d(6085)/'collect-branch.py',str(new)],stdout=f,stderr=sp.STDOUT))
for job in jobs:
    if job.wait()!=0:raise SystemExit(1)

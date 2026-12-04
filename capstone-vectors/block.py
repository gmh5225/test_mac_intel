"""Pause the unchanged C++ driver while opening its original span index."""
import errno
import os
from pathlib import Path
import subprocess as sp
import time

def read_initial_stack(args,env,work):
    exe=Path(args[3]).resolve()
    index=Path(args[8])
    assert index.is_file() and not index.is_symlink() and index.resolve().is_relative_to(work.resolve())
    saved=work/'index-before-probe.tsv'
    assert not saved.exists()
    index.rename(saved)
    try:
        os.mkfifo(index)
        child=sp.Popen(args,env=env,stdout=sp.PIPE,text=True)
        try:
            until=time.monotonic()+12
            while True:
                try:
                    fd=os.open(index,os.O_WRONLY|os.O_NONBLOCK)
                    break
                except OSError as err:
                    if err.errno!=errno.ENXIO or child.poll() is not None or time.monotonic()>=until:raise
                    time.sleep(0.001)
            # The real driver entered main and opened its table. It must wait
            # for its first index record until this out-of-band check ends.
            with os.fdopen(fd,'wb') as pipe:
                proc=Path('/proc')/str(child.pid)
                assert Path(os.readlink(proc/'exe'))==exe
                argv=(proc/'cmdline').read_bytes().split(bytes([0]))[:-1]
                assert argv==list(map(os.fsencode,args[3:])),(argv,args[3:])
                stat=(proc/'stat').read_text().rsplit(') ',1)[1].split()
                pos=int(stat[25]);begin,end=map(int,stat[45:47])
                assert pos and pos%16==0 and pos<begin<end,(pos,begin,end)
                os.set_blocking(pipe.fileno(),True)
                pipe.write(saved.read_bytes())
            raw=child.communicate(timeout=45)[0]
            assert child.returncode==0
            return pos,list(map(int,raw.split()))[2:]
        finally:
            if child.poll() is None:child.kill()
            child.wait()
    finally:
        if index.exists():index.unlink()
        saved.rename(index)

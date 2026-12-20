"""Private instrument: use workbench's production jump driver (no unrelated scroll, graph or F5 passes)."""
import os,sys,subprocess as sp
from pathlib import Path
p=Path("tools/neverd-gui/app/InteractionMetrics.cpp")
src=sp.check_output(["git","show","HEAD:"+str(p)]).decode()
if sys.argv[1]=='reset':
    assert p.read_text()==Path(sys.argv[2]).read_text()
    p.write_text(src)
    raise SystemExit
assert p.read_text()==src
i=src.index('          runSteps({scrollStep')
j=src.index('});',i)+3
s=src[:i]+'''          runSteps({jumpStep("jump_cold"), jumpStep("jump_warm")});'''+src[j:]
s=s.replace('          sample["painted_monotonic_ns"] = paintedMonotonicNs();','''          sample["painted_monotonic_ns"] = paintedMonotonicNs();
          sample["ready"] = listing->searchReady();
          sample["top"] = hexAddress(*listing->topItem());
          sample["current"] = listing->currentLineText();
          sample["listing"] = QString::fromLatin1(QCryptographicHash::hash(
            listing->searchText().toUtf8(), QCryptographicHash::Sha256).toHex());''',1)
assert 'sample["listing"]' in s
p.write_text(s)
Path(sys.argv[2]).write_text(s)

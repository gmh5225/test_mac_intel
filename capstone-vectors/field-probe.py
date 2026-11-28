# Run inside GDB only in an untimed pilot on the benchmark executable.
import gdb,json,os
cfg=json.load(open(os.environ['FIELD_PROBE_INPUT']));seen={};bases=[];wrong=[]
def reg(name):return int(gdb.parse_and_eval('$'+name))
class AllocationReturn(gdb.FinishBreakpoint):
 def stop(self):
  bases.append(reg(cfg['ret']));return False
class Allocation(gdb.Breakpoint):
 def stop(self):
  AllocationReturn(gdb.newest_frame(),internal=True);return False
class LengthCall(gdb.Breakpoint):
 def __init__(self,pc,end):
  self.end=end;super().__init__('*'+pc,internal=True)
 def stop(self):
  if not bases:return False
  arg=reg(cfg['arg'])
  offsets={arg-b for b in bases}
  names=[name for name,off in cfg['fields'].items() if off in offsets]
  if len(names)==1:seen.setdefault(self.end,{}).setdefault(names[0],0);seen[self.end][names[0]]+=1
  else:wrong.append(self.end)
  return False
Allocation('cs_malloc',internal=True)
for pc,end in cfg['sites']:LengthCall(pc,end)
gdb.execute('set pagination off');gdb.execute('set confirm off');gdb.execute('run')
assert len(bases)==1 and bases[0]!=0
json.dump(dict(calls=seen,other=wrong,allocation_count=len(bases)),open(os.environ['FIELD_PROBE_OUTPUT'],'w'))


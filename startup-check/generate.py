from pathlib import Path as P
import hashlib,os,sys,subprocess as sp,concurrent.futures as cf,json,collections as c
src=P(__file__).resolve().parent
def make(t):
 b=t['body'];m=t['meta'];k=m['entry'];w=t['wide'];key='x'+t['hash'][:16];fn='invoke_'+key
 assert hashlib.sha256(b.encode()).hexdigest()==t['hash']
 defs=[];undef=[];names=[]
 def define(a,to):
  defs.append(f'#define {a} {to}');undef.append(f'#undef {a}')
 for role,name in m['labels'].items():
  define(name,{'release':'release_lock'}.get(role,role))
 if t['filter'] and w:define(t['filter'],'filter64')
 st=None
 for g in t['globals']:
  addr=int(g.split('_')[-2 if g.endswith('_bytes') else -1],16);delta=m['state']-addr
  a=g+'_'+key
  if g.startswith('dword_'):
   assert delta==0
   names.append(f'static U {a};');st='&'+a
  elif g+'.b' in b:
   names.append(f'static union {{W w[8192];uint8_t b[32768];}} {a};')
   if f'{g}.b[{delta}]' in b:st=f'(U*)({a}.b+{delta})'
  else:
   names.append(f'static uint8_t {a}[131072];')
   if f'{g}[{delta}]' in b or f'{g} + {delta}'in b or f'(&{g}) + 0x{delta:X}U'in b:st=f'(U*)({a}+{delta})'
  define(g,a)
 assert st,(t['name'],t['globals'],m['state'])
 if w:
  wrap=f'''extern W {fn}(W);
__asm__(".text\\n.globl {fn}\\n.seh_proc {fn}\\n{fn}:\\n"
        "pushq %rbx\\n.seh_pushreg %rbx\\nsubq $32,%rsp\\n.seh_stackalloc 32\\n.seh_endprologue\\n"
        "movq %rcx,%rbx\\ncallq {k}\\naddq $32,%rsp\\npopq %rbx\\nretq\\n.seh_endproc\\n");'''
 else:
  wrap=f'''__attribute__((naked)) static W {fn}(W x) {{
  __asm__("pushl %esi\\nmovl 8(%esp),%esi\\ncalll _{k}\\npopl %esi\\nretl");
}}'''
 args='0,&slots[0],&slots[1],APP'
 if t.get('spec'):
  a,b1,fixed=t['spec'];alias='unk_400000_'+key
  args=f'1,(W*)({alias}+{a}),(W*)({alias}+{b1}),'+('0' if fixed else 'APP')
 return '\n'.join([*names,*defs,b,*undef,wrap]),f'  status |= verify("{t["hash"]}",{fn},{st},{args});'
def pack(cases,num):
 groups=[]
 for t in cases:
  for g in groups:
   if len(g)<num and all(x['entry']!=t['entry'] for x in g):
    g.append(t);break
  else:groups.append([t])
 return groups
def create(cases,wide,dir,limit=10):
 groups=pack([t for t in cases if t['wide']==wide],limit)
 print('groups',wide,len(groups),sum(len(g)for g in groups),flush=True)
 out=[]
 for i,group in enumerate(groups):
  name=('w64'if wide else 'w32')+f'{i:03}'
  code,tests=zip(*(make(x)for x in group))
  f=dir/(name+'.c')
  f.write_text('\n'.join(['#include "support.h"',*code,'int main(void) { int status=0;',*tests,'return status;}\n']))
  out.append((f,group))
 return out
if __name__=='__main__':
 wide=sys.argv[1]=='amd64'
 cases=json.loads((src/'tests.json').read_text())
 program=create(cases,wide,P.cwd())
 def work(job):
  (f,group),opt=job
  key=f.stem+opt
  r=sp.run(['clang-cl','--target='+('x86_64'if wide else'i686')+'-pc-windows-msvc','/nologo','/TC','/std:c11','/MD','/EHa','/guard:cf','/'+opt,'/I'+str(src),'/Fe:'+key+'.exe','/Fo:'+key+'.obj','-Wno-everything','/clang:-fno-strict-aliasing','/clang:-masm=att',str(f),'/link','/guard:cf','legacy_stdio_definitions.lib'],stdout=sp.PIPE,stderr=sp.STDOUT)
  if r.returncode:
   print('BUILD-FAIL',key,r.stdout.decode(errors='replace')[:1400],flush=True);return 1
  r=sp.run([str(P(key+'.exe').resolve())],capture_output=True,timeout=30)
  lines=r.stdout.decode(errors='replace').splitlines()
  if r.returncode or len(lines)!=len(group):
   print('RUN-FAIL',key,hex(r.returncode),[l for l in lines if 'VERIFIED' not in l][:4],group[0]['name'],flush=True);return 1
  for t,line in zip(group,lines):
   if line!=f"VERIFIED {t['hash']} {180 if wide else 160}":print('MISMATCH',key,line,flush=True);return 1
  print('STARTUP',key,' '.join(t['hash'] for t in group),flush=True)
  return 0
 with cf.ThreadPoolExecutor(3)as pool:rc=list(pool.map(work,[(v,o)for v in program for o in ['Od','O2']]))
 print('RESULT',wide,len(program)*2,sum(rc),flush=True)
 sys.exit(int(any(rc)))

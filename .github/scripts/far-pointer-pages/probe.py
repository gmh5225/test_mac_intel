"""Check the data pages with the host's independent page-query API at both optimization levels."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,re,shutil,subprocess as sp,sys
p=Path(__file__).resolve().parent;project=Path(sys.argv[1]).resolve();out=Path(sys.argv[2]).resolve()
src="unittests/devirtualization/x86_64/X64FarPointerContinuationTests.inc"
def git(*args):return sp.check_output(["git","-C",project,*args])
def sha(b):return hashlib.sha256(b).hexdigest()
text=git("show","HEAD:"+src).decode();helper=re.search(r'constexpr char FarPointerDataPages\[\] = R"C\((.+?)\)C";',text,re.S)[1]
assert "PAGE_EXECUTE" not in helper and "PROT_EXEC" not in helper
header="""#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) abort(); } while (0)
"""
query=r"""
static int protection(unsigned char *p, int bits) {
#ifdef _WIN32
  MEMORY_BASIC_INFORMATION info;
  if (VirtualQuery(p, &info, sizeof info) != sizeof info || info.State != MEM_COMMIT)
    return 0;
  return info.Protect == (bits == 3 ? PAGE_READWRITE : bits == 1 ? PAGE_READONLY : PAGE_NOACCESS);
#elif defined(__APPLE__)
  mach_vm_address_t from = (uintptr_t)p;
  mach_vm_size_t size = 0;
  vm_region_basic_info_data_64_t info;
  mach_msg_type_number_t n = VM_REGION_BASIC_INFO_COUNT_64;
  mach_port_t object = MACH_PORT_NULL;
  kern_return_t k = mach_vm_region(mach_task_self(), &from, &size, VM_REGION_BASIC_INFO_64,
                                   (vm_region_info_t)&info, &n, &object);
  if (object != MACH_PORT_NULL) mach_port_deallocate(mach_task_self(), object);
  vm_prot_t want = bits == 3 ? VM_PROT_READ | VM_PROT_WRITE : bits == 1 ? VM_PROT_READ : VM_PROT_NONE;
  return k == KERN_SUCCESS && from <= (uintptr_t)p && (uintptr_t)p - from < size && info.protection == want;
#else
  FILE *maps = fopen("/proc/self/maps", "r");
  if (!maps) return 0;
  char line[1024], mode[5]; unsigned long long lo, hi;
  while (fgets(line, sizeof line, maps))
    if (sscanf(line, "%llx-%llx %4s", &lo, &hi, mode) == 3 &&
        lo <= (uintptr_t)p && (uintptr_t)p < hi) {
      fclose(maps);
      return mode[0] == (bits ? 'r' : '-') && mode[1] == (bits == 3 ? 'w' : '-') && mode[2]=='-';
    }
  fclose(maps);
  return 0;
#endif
}
int main(void) {
  for (size_t n = 2; n <= 4; n += 2) {
    size_t page = 0;
    unsigned char *ram = guarded_data_pages(n, &page);
    CHECK(page >= 4096 && protection(ram, 3) && protection(ram + (n - 1)*page, 0));
    unsigned char *end = ram + (n - 1)*page - 1;
    *end = 83;
    descriptor_page_writable(ram, page, 0);
    CHECK(protection(ram, 1) && !protection(ram, 3) && *end == 83);
    CHECK(protection(ram + (n - 1)*page, 0));
    descriptor_page_writable(ram, page, 1);
    CHECK(protection(ram, 3));
    *ram = 19;
    CHECK(*ram == 19 && *end == 83);
    release_data_pages(ram, n*page);
  }
  puts("2 layouts, read-write, read-only and inaccessible pages verified");
  return 0;
}
"""
inc="#if defined(__APPLE__)\n#include <mach/mach.h>\n#include <mach/mach_vm.h>\n#endif\n"
source=(header+helper+"\n"+inc+query).encode()
cc=shutil.which(sys.argv[3] if len(sys.argv)>3 else "clang")
assert cc
results={}
with TemporaryDirectory(prefix="neverd-page-query-") as t:
    d=Path(t);file=d/"pages.c";file.write_bytes(source);exe=d/("pages.exe" if os.name=="nt" else "pages")
    for opt in ("-O0","-O2"):
        sp.run([cc,"-std=c11","-D_DEFAULT_SOURCE=1",opt,"-Werror",file,"-o",exe],check=True,capture_output=True,timeout=90)
        r=sp.run([exe],capture_output=True,timeout=20,check=True)
        assert r.stdout.decode().strip()=="2 layouts, read-write, read-only and inaccessible pages verified" and not r.stderr
        results[opt]=r.returncode
out.mkdir(exist_ok=True,parents=True)
(out/"page-query.json").write_text(json.dumps(dict(head=git("rev-parse","HEAD").decode().strip(),source=sha(source),helper=sha(helper.encode()),host=platform.platform(),compiler=sp.check_output([cc,"--version"],text=True).splitlines()[0],results=results),indent=2)+"\n")
print(results,flush=True)

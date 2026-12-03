#include <capstone/capstone.h>
#include <dlfcn.h>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vector>

struct API {
 void *library;
 decltype(&cs_open) open;
 decltype(&cs_close) close;
 decltype(&cs_option) option;
 decltype(&cs_disasm_iter) iter;
 decltype(&cs_errno) error;
 explicit API(const char *file) {
  library=dlopen(file,RTLD_NOW|RTLD_LOCAL);if(!library)throw std::runtime_error(dlerror());
  open=(decltype(open))dlsym(library,"cs_open");close=(decltype(close))dlsym(library,"cs_close");option=(decltype(option))dlsym(library,"cs_option");iter=(decltype(iter))dlsym(library,"cs_disasm_iter");error=(decltype(error))dlsym(library,"cs_errno");
  if(!open||!close||!option||!iter||!error)throw std::runtime_error("missing API");
 }
};
struct Machine {
 API &api;csh handle=0;
 Machine(API&a,cs_arch arch,cs_mode mode,bool text,bool detail,bool skip):api(a){
  if(a.open(arch,mode,&handle)||a.option(handle,CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF)||a.option(handle,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF)||a.option(handle,CS_OPT_SKIPDATA,skip?CS_OPT_ON:CS_OPT_OFF)){std::fprintf(stderr,"open/option arch %u mode %#x\n",unsigned(arch),unsigned(mode));throw std::runtime_error("open or option");}
 }
 ~Machine(){api.close(&handle);}
};
static uint32_t word=0x87544a39;
static uint32_t random_word(){word^=word<<13;word^=word>>17;word^=word<<5;return word;}
static uint64_t verified=0;
static unsigned compare(Machine&a, Machine&b,const uint8_t*code,unsigned n,bool detail) {
 Machine* sides[]={&a,&b};cs_insn insns[2];cs_detail extra[2];bool result[2];cs_err error[2];uint64_t pc0=(uint64_t(word)<<32)|~word,ip[2]={pc0,pc0};size_t left[2]={n,n};const uint8_t*cursor[2]={code,code};
 for(unsigned i=0;i<2;++i) {
  auto &d=*sides[i];auto &insn=insns[i];std::memset(&insn,word,sizeof(insn));std::memset(&extra[i],word,sizeof(extra[i]));insn.illegal=insn.is_alias=insn.usesAliasDetails=false;insn.detail=detail ? &extra[i] : nullptr;
  result[i]=d.api.iter(d.handle,&cursor[i],&left[i],&ip[i],&insn);error[i]=d.api.error(d.handle);if(insn.detail!=(detail?&extra[i]:nullptr))throw std::runtime_error("detail pointer");insn.detail=nullptr;
 }
 if(result[0]!=result[1]||error[0]!=error[1]||ip[0]!=ip[1]||left[0]!=left[1]||cursor[0]!=cursor[1]||std::memcmp(insns,insns+1,sizeof(cs_insn))||(detail&&std::memcmp(extra,extra+1,sizeof(cs_detail)))){
  std::fprintf(stderr,"mismatch after %llu at ",(unsigned long long)verified);for(unsigned i=0;i<n;++i)std::fprintf(stderr,"%02x",code[i]);std::fprintf(stderr," sizes %zu,%zu ids %u,%u\n",left[0],left[1],insns[0].id,insns[1].id);std::fprintf(stderr,"insn text: [%.32s] [%.160s] vs [%.32s] [%.160s]\n",insns[0].mnemonic,insns[0].op_str,insns[1].mnemonic,insns[1].op_str);
  for(size_t k=0;k<sizeof(cs_insn);++k)if(((uint8_t*)&insns[0])[k]!=((uint8_t*)&insns[1])[k])std::fprintf(stderr,"insn[%zu] %02x %02x\n",k,((uint8_t*)&insns[0])[k],((uint8_t*)&insns[1])[k]);
  if(detail)for(size_t k=0;k<sizeof(cs_detail);++k)if(((uint8_t*)&extra[0])[k]!=((uint8_t*)&extra[1])[k])std::fprintf(stderr,"detail[%zu] %02x %02x\n",k,((uint8_t*)&extra[0])[k],((uint8_t*)&extra[1])[k]);
  std::exit(3);
 }
 ++verified;
 return result[0] ? insns[0].id : 0;
}

#include <sys/mman.h>
#include <unistd.h>
int main(int argc,char** argv) {
 if(argc!=3)return 1;
 API a(argv[1]),b(argv[2]);
 const size_t page=size_t(sysconf(_SC_PAGESIZE));
 auto base=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
 if(base==MAP_FAILED || mprotect(base+page,page,PROT_NONE)!=0)return 2;
 uint64_t selected=0;
 for(unsigned be=0;be<2;++be) for(unsigned flags=0;flags<16;++flags) {
  bool text=flags&1,detail=flags&2,skip=flags&4;
  cs_mode mode=be?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN;
  Machine x(a,CS_ARCH_AARCH64,mode,text,detail,skip),y(b,CS_ARCH_AARCH64,mode,text,detail,skip);
  if(detail&&(flags&8))for(Machine* m:{&x,&y})if(m->api.option(m->handle,CS_OPT_DETAIL,CS_OPT_ON|CS_OPT_DETAIL_REAL))return 3;
  auto test=[&](uint32_t v,unsigned n) {
   uint8_t* bytes=base+page-n;
   for(unsigned i=0;i<n;++i)bytes[i]=uint8_t(v>>(8*(be?3-i:i)));
   random_word();
   return compare(x,y,bytes,n,detail);
  };
  for(unsigned store=0;store<2;++store)for(unsigned sel=0;sel<4;++sel)
   for(unsigned rn=0;rn<32;++rn)for(unsigned imm=0;imm<16;++imm){
    uint32_t bits=0xe1000000u|(store<<21)|(sel<<13)|(rn<<5)|imm;
    for(unsigned n=0;n<=4;++n){
     unsigned id=test(bits,n);
     if(n==4){
      if(id!=(store?AARCH64_INS_STR:AARCH64_INS_LDR)){std::fprintf(stderr,"ZA opcode %#x id=%u\n",bits,id);return 5;}
      ++selected;
     }
    }
   }
  for(unsigned i=0;i<65536;++i){auto bits=random_word();test(bits,i%5);}
 }
 if(munmap(base,2*page))return 6;
 std::printf("%llu %llu\n",(unsigned long long)verified,(unsigned long long)selected);
}

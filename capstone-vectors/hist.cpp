#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>
extern "C" { unsigned long long census_calls=0; unsigned census_shape=0; }
struct Counts { uint64_t total=0,full=0;std::string sample; std::map<unsigned,uint64_t> shapes; };
static uint64_t fold(uint64_t h,const void *p,size_t n){
 auto *b=static_cast<const uint8_t*>(p);for(size_t i=0;i<n;++i)h=(h^b[i])*UINT64_C(1099511628211);return h;
}
static std::string describe(const cs_insn &o){
 const cs_x86 &x=o.detail->x86;
 std::string s=o.mnemonic;
 s+=o.bytes[0]==0x62?"/evex":o.bytes[0]==0xc4?"/vex3":o.bytes[0]==0xc5?"/vex2":"/legacy";
 for(unsigned i=0;i<x.op_count;++i){
  auto &op=x.operands[i];s+="/";
  if(op.type==X86_OP_IMM)s+="imm";
  else if(op.type==X86_OP_REG)s+="reg";
  else if(op.type==X86_OP_MEM){
   s+=op.mem.base==X86_REG_RIP?"rip":op.mem.index!=X86_REG_INVALID?"sib":op.mem.base!=X86_REG_INVALID?"base":"abs";
   s+=std::to_string(x.encoding.disp_size);
  }else s+=std::to_string(op.type);
  s+=":"+std::to_string(op.size);
 }
 return s;
}
int main(int argc,char **argv){
 if(argc!=4)return 1;csh h;
 if(cs_open(CS_ARCH_X86,atoi(argv[1])==32?CS_MODE_32:CS_MODE_64,&h)||cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 2;
 std::ifstream f(argv[2],std::ios::binary),spans(argv[3]);if(!f||!spans)return 3;
 std::vector<uint8_t> raw{std::istreambuf_iterator<char>(f),{}};std::map<std::string,Counts> rows;
 cs_insn o={};cs_detail d={};o.detail=&d;uint64_t hash=1,accepted=0,rejected=0,returned=0,attempts=0;
 size_t off,left;uint64_t addr;
 while(spans>>off>>left>>addr){
  if(off>raw.size()||left>raw.size()-off)return 4;
  const uint8_t *p=raw.data()+off;
  while(left){
   census_shape=0;auto before=census_calls;auto *at=p;auto ok=X86_disasmIterText(h,&p,&left,&addr,&o);auto delta=census_calls-before;
   if(delta>1||o.detail!=&d)return 5;
   ++attempts;hash=fold(hash,&ok,sizeof(ok));
   if(!ok){++p;--left;++addr;++rejected;continue;}
   if(!o.size||p!=at+o.size)return 6;
   ++accepted;returned+=delta;
   auto &c=rows[describe(o)];++c.total;c.full+=delta;
   if(census_shape){if(!delta)return 8;++c.shapes[census_shape-1];}
   if(delta&&c.sample.empty()){
    for(unsigned i=0;i<o.size;++i){char z[3];std::snprintf(z,sizeof(z),"%02x",o.bytes[i]);c.sample+=z;}
   }
   auto *saved=o.detail;o.detail=nullptr;hash=fold(hash,&o,sizeof(o));hash=fold(hash,&d,sizeof(d));o.detail=saved;
  }
 }
 if(!spans.eof()||accepted==0)return 7;
 std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %llu\n",hash,attempts,accepted,rejected,returned,census_calls);
 for(auto &entry:rows){
  const auto &v=entry.second;
  std::printf("%s\t%" PRIu64 "\t%" PRIu64 "\t%s\t",entry.first.c_str(),v.total,v.full,v.sample.c_str());
  for(auto kv:v.shapes)std::printf("%u:%" PRIu64 ",",kv.first,kv.second);
  std::putchar('\n');
 }
 cs_close(&h);
}


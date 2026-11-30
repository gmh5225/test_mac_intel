//===- compare.cpp - Compare x86 decoder API workloads -------------------===//
//
// NeverD Decompiler
//
//===----------------------------------------------------------------------===//
/// \file
/// Compare x86 decoder API workloads. Benchmark-only; not linked into NeverD.

#include <algorithm>
#include <cstring>
#include "arch/X86/X86ScanAdapter.h"
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef __APPLE__
#include <pthread/qos.h>
#endif
#ifdef USE_BATCH
#include "arch/X86/X86ScanAdapter.h"
#endif

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <capstone/capstone.h>

struct Result {
  uint64_t instructions = 0, rejected = 0;
  uint64_t boundaries = 0xcbf29ce484222325ULL, values = 0;
};
extern "C" void *iced_create(unsigned bits, unsigned mode);
extern "C" void iced_run(void *, const uint8_t *, size_t, unsigned, uint64_t, Result *);
extern "C" void iced_destroy(void *);

static void record(Result &r, size_t offset, size_t length, bool ok) {
  r.boundaries =
      (r.boundaries ^ ((offset << 5) | (length << 1) | ok)) * 1099511628211ULL;
  if (ok)
    ++r.instructions;
  else
    ++r.rejected;
}
static void text_value(Result &r, const char *s) {
  size_t n = 0;
  n=std::strlen(s);
  r.values += n + (n ? static_cast<unsigned char>(s[n - 1]) : 0);
}

#include <array>
#include <map>
#include <numeric>
#include <random>
#include <limits>
#include <time.h>
struct Class { std::string name; uint64_t count = 0; };
struct Range { size_t off, len; uint64_t addr; size_t ordinal, count; };
constexpr unsigned epochs = 7, stride = 32;
static std::vector<std::array<uint32_t, epochs>> elapsed[4];
static std::vector<uint16_t> classes;
static uint32_t epoch, engine;
static volatile uint64_t witness;
extern "C" __attribute__((noinline)) uint64_t sample_clock()
{
    timespec t; if(clock_gettime(CLOCK_MONOTONIC_RAW,&t)) std::abort();
    return uint64_t(t.tv_sec)*1000000000+t.tv_nsec;
}
extern "C" __attribute__((noinline)) void sample_end(size_t i,uint64_t start,uint64_t result)
{
    const auto end=sample_clock();
    if(i>=classes.size() || elapsed[engine][i][epoch] || end < start || end-start>=UINT32_MAX)
        std::abort();
    elapsed[engine][i][epoch]=uint32_t(end-start)+1;
    witness=result;
}
extern "C" void iced_run_sampled(void *,const uint8_t *,size_t,unsigned,uint64_t,Result *,size_t,size_t);
static void require(bool value,const char *s){if(!value){std::fprintf(stderr,"%s\n",s);std::exit(12);}}
static bool equal(const Result &a,const Result &b){return a.instructions==b.instructions && a.rejected==b.rejected && a.boundaries==b.boundaries && a.values==b.values;}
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
template<auto Next>
static Result cs_sample(const uint8_t *bytes,size_t count,csh handle,cs_insn *insn,uint64_t start_ip,unsigned mode, size_t ordinal, size_t phase) {
  Result result;
  {
    const uint8_t *cursor = bytes;
    size_t left = count;
    uint64_t ip = start_ip;
    while (left) {
      const size_t index=ordinal++;
      const bool sampled=(index&31)==phase;
      const uint64_t tick=sampled?sample_clock():0;
      size_t offset = cursor - bytes;
      bool ok = Next(handle, &cursor, &left, &ip, insn);
      record(result, offset, ok ? insn->size : 1, ok);
      if (!ok) {
        ++cursor;
        --left;
        ++ip;
        if(sampled)sample_end(index,tick,result.values^result.boundaries);
        continue;
      }
      if (!insn->size)
        throw std::runtime_error("zero instruction length");
      result.values += insn->id;
      if (mode) {
        text_value(result, insn->mnemonic);
        text_value(result, insn->op_str);
      }
      if (mode == 2 || mode == 4) {
        if (mode==2) {
        cs_regs read, written;
        uint8_t nr = 0, nw = 0;
        if (cs_regs_access(handle, insn, read, &nr, written, &nw) != CS_ERR_OK)
          throw std::runtime_error("cs_regs_access");
        for (unsigned i = 0; i < nr; ++i)
          result.values += read[i];
        for (unsigned i = 0; i < nw; ++i)
          result.values += written[i];
        }
        const auto &x = insn->detail->x86;
        result.values += x.eflags + insn->detail->groups_count;
        for (unsigned i = 0; i < x.op_count; ++i) {
          const auto &o = x.operands[i];
          result.values += o.type + o.size + o.access;
          if (o.type == X86_OP_REG)
            result.values += o.reg;
          if (o.type == X86_OP_IMM)
            result.values += o.imm;
          if (o.type == X86_OP_MEM)
            result.values += uint64_t(o.mem.segment) + o.mem.base +
                             o.mem.index + o.mem.scale + o.mem.disp;
        }
      }
      if(sampled)sample_end(index,tick,result.values^result.boundaries);
    }
  }
  return result;
}
int main(int argc,char **argv)
{
    if(argc!=6)return 2;std::ifstream route(argv[5]);require(route.good(),"route input");unsigned bits=std::stoul(argv[1]),mode=std::stoul(argv[2]);
    require((bits==32||bits==64)&&(mode==1||mode==2),"profile");
    std::ifstream input(argv[3],std::ios::binary),spans(argv[4]);require(input.good()&&spans.good(),"inputs");
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(input),{}};
    std::map<std::string,unsigned> ids;std::vector<Class> names;std::vector<Range> ranges;
    csh h=0;require(cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,&h)==CS_ERR_OK,"open");
    require(cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)==CS_ERR_OK,"prepass");cs_insn *o=cs_malloc(h);require(o,"alloc");
    Range range{};while(spans>>range.off>>range.len>>range.addr){
        require(range.off<=bytes.size()&&range.len<=bytes.size()-range.off,"extent");
        const uint8_t *p=bytes.data()+range.off;size_t n=range.len;uint64_t ip=range.addr;
        range.ordinal=classes.size();
        while(n){
            auto address=ip;bool ok=X86_disasmIterText(h,&p,&n,&ip,o);
            uint64_t raw_address;unsigned size,instruction_id;char code;
            require(bool(route>>raw_address>>size>>instruction_id>>code)&&raw_address==address,"route address");
            require(ok?(o->id==instruction_id && o->size==size && (code=='D'||code=='G'||code=='B'||code=='R')):(!size&&!instruction_id&&code=='I'),"route record");
            std::string name=std::string(1,code)+"/"+(ok?describe(*o):"invalid");
            if(!ok){++p;--n;++ip;}
            auto pos=ids.emplace(name,unsigned(ids.size()));unsigned id=pos.first->second;
            if(pos.second)names.push_back({name,0});
            require(id<UINT16_MAX,"class overflow");
            ++names[id].count;classes.push_back(uint16_t(id));
        }
        range.count=classes.size()-range.ordinal;ranges.push_back(range);
    }
    char extra;require(!(route>>extra) && route.eof(),"unused route");require(spans.eof()&&!ranges.empty(),"empty extents");
    cs_free(o,1);
    require(cs_option(h,CS_OPT_DETAIL,mode==2?CS_OPT_ON:CS_OPT_OFF)==CS_ERR_OK,"detail");o=cs_malloc(h);require(o,"record");
    void *ice=iced_create(bits,mode|8);require(ice,"iced");
    for(auto &z:elapsed)z.resize(classes.size());
    std::vector<std::array<Result,4>> check(ranges.size());
    const uint64_t clock1=sample_clock(); uint64_t clock2=clock1;
    for(unsigned i=0;i<4096;++i)clock2=sample_clock();
    std::printf("clock %llu\n",(unsigned long long)(clock2-clock1));
    std::mt19937 rng(7361);
    for(epoch=0;epoch<epochs;++epoch){
        std::array<unsigned,stride> phases{};std::iota(phases.begin(),phases.end(),0);std::shuffle(phases.begin(),phases.end(),rng);
        for(unsigned phase:phases){
            std::array<unsigned,4> order{0,1,2,3};std::shuffle(order.begin(),order.end(),rng);
            for(unsigned which:order){
                engine=which;
                for(size_t j=0;j<ranges.size();++j){
                    const Range &s=ranges[j];auto p=bytes.data()+s.off;Result x;
                    if(engine==0||engine==3)x=cs_sample<X86_disasmIterText>(p,s.len,h,o,s.addr,mode,s.ordinal,phase);
                    else if(engine==1)x=cs_sample<cs_disasm_iter>(p,s.len,h,o,s.addr,mode,s.ordinal,phase);
                    else iced_run_sampled(ice,p,s.len,1,s.addr,&x,s.ordinal,phase);
                    require(x.instructions+x.rejected==s.count,"ordinal mismatch");
                    if(epoch==0 && phase==phases[0])check[j][engine]=x;
                    else require(equal(check[j][engine],x),"changed output");
                }
            }
        }
    }
    uint64_t verified=0;
    for(auto &set:check){
        for(unsigned e=1;e<4;++e)require(set[0].boundaries==set[e].boundaries && set[0].instructions==set[e].instructions && set[0].rejected==set[e].rejected,"engine boundaries");
        require(equal(set[0],set[1])&&equal(set[0],set[3]),"private/public record values");
        verified+=set[0].instructions+set[0].rejected;
    }
    require(verified==classes.size(),"record count");
    std::vector<std::array<uint64_t,4>> totals(names.size());
    for(size_t i=0;i<classes.size();++i)for(unsigned e=0;e<4;++e){
        auto &samples=elapsed[e][i];std::sort(samples.begin(),samples.end());
        require(samples[0]>0,"unsampled ordinal");
        totals[classes[i]][e]+=samples[epochs/2]-1;
    }
    for(size_t j=0;j<names.size();++j){
        std::printf("%s\t%llu",names[j].name.c_str(),(unsigned long long)names[j].count);
        for(auto v:totals[j])std::printf("\t%llu",(unsigned long long)v);
        std::putchar('\n');
    }
    iced_destroy(ice);cs_free(o,1);cs_close(&h);
}

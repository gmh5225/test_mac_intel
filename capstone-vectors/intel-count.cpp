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
#include "text-size.h"

// Diagnostic only. Wrap external edges of the release archive, not the timed reader.
#include <map>
#include <tuple>
#include <utility>
struct cs_struct;
struct X86SimpleRegister;
struct X86SimpleOutput;
static unsigned path;
static bool collecting;
static bool scanning;
using Key = std::tuple<unsigned,std::string,std::string,int>;
static std::map<Key,unsigned long long> counts;
static void observe(const uint8_t *p, size_t n, bool ok, const cs_insn *insn) {
    if(!collecting) return;
    char buf[16];
    unsigned len=1;
    if(ok && insn->size>1) {
        unsigned first=p[0];
        if(first==0x62)len=5;
        else if(first==0xc4)len=4;
        else if(first==0xc5)len=3;
        else {
            if(first==0x66||first==0xf2||first==0xf3)len++;
            if(len<=insn->size && (p[len-1]&0xf0)==0x40)len++;
            if(len<=insn->size && p[len-1]==0x0f)len++;
            if(len<=insn->size && (p[len-1]==0x38||p[len-1]==0x3a)&&len>1&&p[len-2]==0x0f)len++;
        }
        len=std::min(len,(unsigned)insn->size);
    }
    if(len>n || len>5)std::abort();
    for(unsigned j=0;j<len;j++)std::snprintf(buf+2*j,3,"%02x",p[j]);
    std::string form(buf);
    if (ok) {
        size_t m, o; X86_textSize(insn,&m,&o);
        if(m!=strlen(insn->mnemonic)||o!=strlen(insn->op_str))std::abort();
        form+="/"+std::to_string(m)+":"+std::to_string(o);
    }
    if (ok && insn->size>len) {
        char out[10]; unsigned w=std::min((unsigned)insn->size-len,2u);
        for(unsigned i=0;i<w;i++)std::snprintf(out+2*i,3,"%02x",p[len+i]);
        form+="/";form+=out;
    }
    if (scanning) {
        ++counts[{path,form,ok?std::to_string(insn->id):"FAIL",ok?int(insn->size):0}];
        return;
    }
    ++counts[{path,form,ok?insn->mnemonic:"FAIL",ok&&std::strchr(insn->op_str,'[')!=nullptr}];
}
static void dump_counts(){
    for(auto &t:counts){
        auto &[edges,lead,op,mem]=t.first;
        std::printf("%u\t%s\t%s\t%d\t%llu\n",edges,lead.c_str(),op.c_str(),mem,t.second);
    }
}
extern "C" {
#define EDGE(name,bit) \
bool __attribute__((preserve_most)) __real_##name(cs_struct*,const uint8_t*,size_t,cs_insn*,uint16_t*,bool); \
bool __attribute__((preserve_most)) __wrap_##name(cs_struct*h,const uint8_t*c,size_t n,cs_insn*i,uint16_t*l,bool b) { \
  path|=(bit);return __real_##name(h,c,n,i,l,b); }
EDGE(cs_decode_full_insn,4)
EDGE(X86_decodeOutputMiss64,2)
}

struct Result {
  uint64_t instructions = 0, rejected = 0;
  uint64_t boundaries = 0xcbf29ce484222325ULL, values = 0;
};
extern "C" void *iced_create(unsigned bits, unsigned mode);
extern "C" void iced_run(void *, const uint8_t *, size_t, unsigned, uint64_t, Result *);
extern "C" void iced_destroy(void *);

static double process_cpu_ns() {
#ifdef _WIN32
  FILETIME created, exited, kernel, user;
  if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user))
    throw std::runtime_error("GetProcessTimes");
  auto ticks = [](FILETIME t) {
    return (uint64_t(t.dwHighDateTime) << 32) | t.dwLowDateTime;
  };
  return double(ticks(kernel) + ticks(user)) * 100;
#else
  const auto ticks = std::clock();
  if (ticks == std::clock_t(-1))
    throw std::runtime_error("clock");
  return double(ticks) * 1e9 / CLOCKS_PER_SEC;
#endif
}

static void record(Result &r, size_t offset, size_t length, bool ok) {
  r.boundaries =
      (r.boundaries ^ ((offset << 5) | (length << 1) | ok)) * 1099511628211ULL;
  if (ok)
    ++r.instructions;
  else
    ++r.rejected;
}
static void text_value(Result &r, const char *s) {
#if defined(FIRST_BYTE)
  r.values += static_cast<unsigned char>(*s);
#else
  const size_t n = std::strlen(s);
  r.values += n + (n ? static_cast<unsigned char>(s[n - 1]) : 0);
#endif
}

template<auto Next>
static Result cs_span(const uint8_t *bytes,size_t count,csh handle,cs_insn *insn,uint64_t start_ip,unsigned mode) {
  Result result;
  {
    const uint8_t *cursor = bytes;
    size_t left = count;
    uint64_t ip = start_ip;
    while (left) {
      size_t offset = cursor - bytes;
      path=0;
      bool ok = Next(handle, &cursor, &left, &ip, insn);
      observe(bytes+offset,count-offset,ok,insn);
      record(result, offset, ok ? insn->size : 1, ok);
      if (!ok) {
        ++cursor;
        --left;
        ++ip;
        continue;
      }
      if (!insn->size)
        throw std::runtime_error("zero instruction length");
      result.values += insn->id;
      if (mode) {
#ifdef BOUNDED_TEXT_SIZE
        size_t m, o;
        X86_textSize(insn, &m, &o);
        result.values += m + (m ? static_cast<unsigned char>(insn->mnemonic[m - 1]) : 0);
        result.values += o + (o ? static_cast<unsigned char>(insn->op_str[o - 1]) : 0);
#else
        text_value(result, insn->mnemonic);
        text_value(result, insn->op_str);
#endif
      }
      if (mode == 3) {
        asm volatile("" : : "r"(insn->detail) : "memory");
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
    }
  }
  return result;
}
__attribute__((noinline))
static Result cs_span_runtime(decltype(&cs_disasm_iter) Next,const uint8_t *bytes,size_t count,csh handle,cs_insn *insn,uint64_t start_ip,unsigned mode) {
  Result result;
  {
    const uint8_t *cursor = bytes;
    size_t left = count;
    uint64_t ip = start_ip;
    while (left) {
      size_t offset = cursor - bytes;
      path=0;
      bool ok = Next(handle, &cursor, &left, &ip, insn);
      observe(bytes+offset,count-offset,ok,insn);
      record(result, offset, ok ? insn->size : 1, ok);
      if (!ok) {
        ++cursor;
        --left;
        ++ip;
        continue;
      }
      if (!insn->size)
        throw std::runtime_error("zero instruction length");
      result.values += insn->id;
      if (mode) {
#ifdef BOUNDED_TEXT_SIZE
        size_t m, o;
        X86_textSize(insn, &m, &o);
        result.values += m + (m ? static_cast<unsigned char>(insn->mnemonic[m - 1]) : 0);
        result.values += o + (o ? static_cast<unsigned char>(insn->op_str[o - 1]) : 0);
#else
        text_value(result, insn->mnemonic);
        text_value(result, insn->op_str);
#endif
      }
      if (mode == 3) {
        asm volatile("" : : "r"(insn->detail) : "memory");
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
    }
  }
  return result;
}
extern "C" X86ScanBatchResult X86_scanBatch64(csh, const uint8_t *, size_t, uint64_t, uint32_t *, size_t) __attribute__((weak));
extern "C" X86ScanBatchResult X86_scanBatch32(csh, const uint8_t *, size_t, uint64_t, uint32_t *, size_t) __attribute__((weak));
template <bool Audit, auto Next = X86_scanBatch>
static Result batch_span(const uint8_t *bytes, size_t size, csh handle, cs_insn *insn, uint64_t start_ip) {
  Result out;
  size_t pos=0;
  while(pos<size) {
    uint32_t packed[64];
    const auto got=Next(handle,bytes+pos,size-pos,start_ip+pos,packed,64);
    if(got.count) {
      size_t initial=pos;
      if constexpr(Audit) if(got.count>64)throw std::runtime_error("batch capacity");
      for(size_t i=0;i<got.count;++i) {
        const unsigned n=packed[i]&255, id=packed[i]>>8;
        if constexpr(Audit) {
          const uint8_t *p=bytes+pos;size_t left=size-pos;uint64_t ip=start_ip+pos;
          if(!n || n>left || !cs_disasm_iter(handle,&p,&left,&ip,insn) || n!=insn->size ||
             id!=insn->id || p!=bytes+pos+n || left!=size-pos-n || ip!=start_ip+pos+n)
            throw std::runtime_error("batch/public record mismatch");
        }
        record(out,pos,n,true);out.values+=id;pos+=n;
      }
      if constexpr(Audit) if(pos-initial!=got.bytes)throw std::runtime_error("byte count");
      continue;
    }
    const uint8_t *p=bytes+pos;size_t left=size-pos;uint64_t ip=start_ip+pos;
    bool ok=cs_disasm_iter(handle,&p,&left,&ip,insn);
    unsigned n=ok?insn->size:1;
    record(out,pos,n,ok);
    if(ok)out.values+=insn->id;
    pos+=n;
  }
  return out;
}

extern "C" size_t iced_trace(unsigned, const uint8_t *, size_t, uint64_t, uint8_t *);

struct Span { size_t offset, size; uint64_t ip; };
static void add_result(Result &total,const Result &span,const Span &range) {
  total.instructions += span.instructions; total.rejected += span.rejected;
  total.boundaries = ((total.boundaries ^ range.ip) * 1099511628211ULL ^ span.boundaries) * 1099511628211ULL;
  total.values += span.values;
}

int main(int argc,char **argv) {
  if(argc!=7) return 2;
  std::string engine=argv[1];
  unsigned mode=std::stoul(argv[2]), reps=std::stoul(argv[3]);
  if (mode>4 || !reps) return 2;
  std::ifstream file(argv[4],std::ios::binary), table(argv[5]);
  std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(file), {}};
  std::vector<Span> spans;
  Span span{};
  while(table>>span.offset>>span.size>>span.ip) {
    if(!span.size || span.offset>bytes.size() || span.size>bytes.size()-span.offset) return 3;
    spans.push_back(span);
  }
  if(!table.eof() || spans.empty()) return 3;
  unsigned bits=std::stoul(argv[6]);
  csh handle=0;
  if(cs_open(CS_ARCH_X86,bits==16?CS_MODE_16:(bits==32?CS_MODE_32:CS_MODE_64),&handle)!=CS_ERR_OK ||
     cs_option(handle,CS_OPT_DETAIL,mode>=2 ? CS_OPT_ON : CS_OPT_OFF)!=CS_ERR_OK ||
     cs_option(handle,CS_OPT_TEXT,mode ? CS_OPT_ON : CS_OPT_OFF)!=CS_ERR_OK) return 4;

  cs_insn *insn=cs_malloc(handle);
  if(!insn) return 5;
  if(engine!="capstone" && engine!="private") return 6;
  {
    auto run=[&](unsigned n) {
      Result all;
      for(unsigned i=0;i<n;++i) for(auto f:spans) {
        Result row;
        const auto next = engine=="capstone" ? cs_disasm_iter : X86_disasmIterText;
        if(mode) row=cs_span_runtime(next,bytes.data()+f.offset,f.size,handle,insn,f.ip,mode);
        else if(engine=="capstone") row=cs_span<cs_disasm_iter>(bytes.data()+f.offset,f.size,handle,insn,f.ip,mode);
        else if(engine=="private" && !mode) row=batch_span<false,X86_scanNativeBatch>(bytes.data()+f.offset,f.size,handle,insn,f.ip);
        add_result(all,row,f);
      }
      return all;
    };
#ifdef _WIN32
    DWORD_PTR mask,system;
    if(!GetProcessAffinityMask(GetCurrentProcess(),&mask,&system) || !mask ||
       !SetThreadAffinityMask(GetCurrentThread(),mask & -mask)) return 7;
#endif
    Result warm=run(1);
    auto start=std::chrono::steady_clock::now();
#ifdef _WIN32
    ULONG64 t0,t1; if(!QueryThreadCycleTime(GetCurrentThread(),&t0)) return 7;
#else
    double t0=process_cpu_ns();
#endif
    collecting=true;Result timed=run(reps);
#ifdef _WIN32
    if(!QueryThreadCycleTime(GetCurrentThread(),&t1)) return 7;
#else
    double t1=process_cpu_ns();
#endif
    auto duration=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
    if(warm.instructions*reps!=timed.instructions || warm.rejected*reps!=timed.rejected) return 8;
    std::printf("%llu %lld %llu %llu %llu %llu\n",(unsigned long long)(t1-t0),(long long)duration,
       (unsigned long long)timed.instructions,(unsigned long long)timed.rejected,
       (unsigned long long)timed.boundaries,(unsigned long long)timed.values);
  }
  dump_counts();
  cs_free(insn,1); cs_close(&handle);
}

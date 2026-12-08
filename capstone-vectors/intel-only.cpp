//===- compare.cpp - Compare x86 decoder API workloads -------------------===//
//
// NeverD Decompiler
//
//===----------------------------------------------------------------------===//
/// \file
/// Compare x86 decoder API workloads. Benchmark-only; not linked into NeverD.

#include <algorithm>
#include <cstring>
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
  if(engine != "iced" && engine != "fast" && engine != "fast-first") return 6;
  void *iced = iced_create(bits, mode | (engine == "fast-first" ? 24 : engine == "fast" ? 8 : 0));
  if(!iced) return 5;
  {
    auto run=[&](unsigned n) {
      Result all;
      for(unsigned i=0;i<n;++i) for(auto f:spans) {
        Result row;
        iced_run(iced,bytes.data()+f.offset,f.size,1,f.ip,&row);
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
    Result timed=run(reps);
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
  iced_destroy(iced);
}

"""Private baseline phase accounting only. No counter in the timed production libraries."""
from pathlib import Path
import sys
f=Path(sys.argv[1])
s=f.read_text()
def repl(a,b):
    global s
    assert s.count(a)==1, a
    s=s.replace(a,b)
repl('#include <map>', '''#include <map>
#include <chrono>
#include <cstdio>''')
repl('  llvm::json::Array Arr;\n  uint64_t Span = 0;', '''  using Clock = std::chrono::steady_clock;
  auto Start = Clock::now();
  auto Last = Start;
  long long RowNS=0, DecodeNS=0, HexNS=0, FlowNS=0;
  unsigned Rows=0;
  llvm::json::Array Arr;
  uint64_t Span = 0;''')
repl('  InstructionFlowScratch Scratch;\n  const bool ModeKnown = decodeNativeRange(', '''  InstructionFlowScratch Scratch;
  Last = Clock::now();
  const auto LookupNS = (Last - Start).count();
  const bool ModeKnown = decodeNativeRange(''')
repl('        auto Obj = nativeInstructionRow(S, DI, Bytes, Sz, Options, Scratch);\n        Arr.push_back(std::move(Obj));','''        auto A=Clock::now();
        DecodeNS+=(A-Last).count();
        ++Rows;
        auto Obj = nativeInstructionRow(S, DI, Bytes, Sz, Options, Scratch, &HexNS, &FlowNS);
        Arr.push_back(std::move(Obj));
        Last=Clock::now();
        RowNS+=(Last-A).count();''')
repl('                                        InstructionFlowScratch &Scratch) {\n  const TargetRegInfo &Registers', '''                                        InstructionFlowScratch &Scratch,
                                        long long *HexNS=nullptr, long long *FlowNS=nullptr) {
  auto Tick=std::chrono::steady_clock::now();
  const TargetRegInfo &Registers''')
repl('  llvm::json::Object Obj;\n  Obj["addr"] = vaHex(DI.Addr);','''  if(HexNS) *HexNS+=(std::chrono::steady_clock::now()-Tick).count();
  llvm::json::Object Obj;
  Obj["addr"] = vaHex(DI.Addr);''')
repl('    const InstructionFlow Flow =\n        Scratch.summarize(S->Img, S->Dec, DI,','''    auto Lift=std::chrono::steady_clock::now();
    const InstructionFlow Flow =
        Scratch.summarize(S->Img, S->Dec, DI,''')
repl('                          Options & NEVERD_DISASM_STACK ? &Registers : nullptr);','''                          Options & NEVERD_DISASM_STACK ? &Registers : nullptr);
    if(FlowNS) *FlowNS+=(std::chrono::steady_clock::now()-Lift).count();''')
repl('  return dupStr(jsonToString(llvm::json::Value(std::move(Arr))));\n}\n\n// ===--------------------------------------------------------------------===//\n// Direct references','''  auto Encode=Clock::now();
  char *Result=dupStr(jsonToString(llvm::json::Value(std::move(Arr))));
  auto Stop=Clock::now();
  fprintf(stderr, "PHASE %llu %u %u %lld %lld %lld %lld %lld %lld %lld\\n",
           (unsigned long long)Addr,Options,Rows,(long long)LookupNS,DecodeNS,HexNS,FlowNS,
           RowNS-HexNS-FlowNS,(long long)(Stop-Encode).count(),(long long)(Stop-Start).count());
  return Result;
}

// ===--------------------------------------------------------------------===//
// Direct references''')
f.write_text(s)

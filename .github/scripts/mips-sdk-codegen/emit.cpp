#include <llvm-c/Core.h>
#include <llvm-c/IRReader.h>
#include <llvm-c/Target.h>
#include <llvm-c/TargetMachine.h>

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/resource.h>
#endif

static double processCPUSeconds() {
#ifdef _WIN32
  FILETIME created, ended, kernel, user;
  if (!GetProcessTimes(GetCurrentProcess(), &created, &ended, &kernel, &user))
    std::abort();
  const auto ticks = [](FILETIME time) {
    return (static_cast<unsigned long long>(time.dwHighDateTime) << 32) |
           time.dwLowDateTime;
  };
  return (ticks(kernel) + ticks(user)) * 1e-7;
#else
  rusage usage{};
  if (getrusage(RUSAGE_SELF, &usage) != 0)
    std::abort();
  return usage.ru_utime.tv_sec + usage.ru_stime.tv_sec +
         (usage.ru_utime.tv_usec + usage.ru_stime.tv_usec) * 1e-6;
#endif
}

int main(int argc, char **argv) {
  if (argc != 8)
    return 2;
  LLVMInitializeMipsTargetInfo();
  LLVMInitializeMipsTarget();
  LLVMInitializeMipsTargetMC();
  LLVMInitializeMipsAsmPrinter();
  LLVMInitializeMipsAsmParser();
  LLVMContextRef context = LLVMContextCreate();
  LLVMMemoryBufferRef ir = nullptr;
  LLVMModuleRef original = nullptr;
  LLVMTargetRef target = nullptr;
  char *error = nullptr;
  if (LLVMCreateMemoryBufferWithContentsOfFile(argv[1], &ir, &error) ||
      LLVMParseIRInContext2(context, ir, &original, &error) ||
      LLVMGetTargetFromTriple(argv[2], &target, &error)) {
    std::fprintf(stderr, "%s\n", error);
    return 1;
  }
  LLVMSetTarget(original, argv[2]);
  auto options = LLVMCreateTargetMachineOptions();
  LLVMTargetMachineOptionsSetCPU(options, argv[3]);
  LLVMTargetMachineOptionsSetABI(options, argv[4]);
  LLVMTargetMachineOptionsSetFeatures(options, argv[5]);
  LLVMTargetMachineOptionsSetRelocMode(options, LLVMRelocPIC);
  LLVMTargetMachineOptionsSetCodeGenOptLevel(options, LLVMCodeGenLevelDefault);
  auto machine = LLVMCreateTargetMachineWithOptions(target, argv[2], options);
  LLVMDisposeTargetMachineOptions(options);
  auto layout = LLVMCreateTargetDataLayout(machine);
  LLVMSetModuleDataLayout(original, layout);

  const int rounds = std::atoi(argv[6]);
  if (rounds < 1)
    return 2;
  double cpu = 0;
  std::string expected;
  for (int i = 0; i < rounds + 3; ++i) {
    auto module = LLVMCloneModule(original);
    LLVMMemoryBufferRef object = nullptr;
    const double start = processCPUSeconds();
    if (LLVMTargetMachineEmitToMemoryBuffer(machine, module, LLVMObjectFile,
                                            &error, &object)) {
      std::fprintf(stderr, "%s\n", error);
      return 1;
    }
    if (i >= 3)
      cpu += processCPUSeconds() - start;
    std::string bytes(LLVMGetBufferStart(object), LLVMGetBufferSize(object));
    if (i == 0)
      expected = bytes;
    if (expected != bytes)
      return 3;
    LLVMDisposeMemoryBuffer(object);
    LLVMDisposeModule(module);
  }
  std::ofstream output(argv[7], std::ios::binary);
  output.write(expected.data(), expected.size());
  output.close();
  if (!output)
    return 4;
  LLVMDisposeTargetData(layout);
  LLVMDisposeTargetMachine(machine);
  LLVMDisposeModule(original);
  LLVMDisposeMemoryBuffer(ir);
  LLVMContextDispose(context);
  std::printf("%.9f\n", cpu);
}

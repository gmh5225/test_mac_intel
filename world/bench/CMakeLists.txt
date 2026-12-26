cmake_minimum_required(VERSION 3.24)
project(WorldRace LANGUAGES C CXX)
# Capstone enters the way NeverD builds it: same architectures, same flags,
# linked through its own targets so that the platform's fast paths apply.
set(CAPSTONE_SOURCE "" CACHE PATH "Capstone checkout")
set(RIVALS "" CACHE PATH "Directory with the built rivals")
set(CAPSTONE_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(CAPSTONE_BUILD_STATIC_LIBS ON CACHE BOOL "" FORCE)
set(CAPSTONE_BUILD_CSTOOL OFF CACHE BOOL "" FORCE)
set(CAPSTONE_BUILD_LEGACY_TESTS OFF CACHE BOOL "" FORCE)
set(CAPSTONE_BUILD_CSTEST OFF CACHE BOOL "" FORCE)
set(CAPSTONE_ARCHITECTURE_DEFAULT OFF CACHE BOOL "" FORCE)
foreach(arch X86 ARM AARCH64 RISCV PPC SPARC XTENSA MIPS)
  set(CAPSTONE_${arch}_SUPPORT ON CACHE BOOL "" FORCE)
endforeach()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_C_COMPILER_ID STREQUAL "Clang"
   AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64)$")
  set(CAPSTONE_MIPS_PRECHECK_PRINTED_ALIAS ON)
  set(CAPSTONE_MIPS_FINAL_OUTPUT_TRIM ON)
  set(CAPSTONE_X86_NEAR_INDIRECT_OUTPUT ON)
endif()
add_subdirectory("${CAPSTONE_SOURCE}" capstone)
if(TARGET capstone_x86_printer_access)
  target_link_libraries(capstone_x86_printer_access INTERFACE capstone_static)
endif()
foreach(object IN ITEMS capstone capstone_x86_iter32 capstone_x86_iter64)
  if(TARGET ${object})
    target_compile_options(${object} PRIVATE
      "$<$<NOT:$<CONFIG:Debug>>:-O3;-fomit-frame-pointer>"
      "$<$<COMPILE_LANG_AND_ID:C,Clang,AppleClang>:-Wno-error=incompatible-pointer-types-discards-qualifiers>")
    target_compile_definitions(${object} PRIVATE "$<$<NOT:$<CONFIG:Debug>>:NDEBUG>")
  endif()
endforeach()
set(B "${RIVALS}/b")
add_executable(world world.cpp c_rivals.c)
target_compile_features(world PRIVATE cxx_std_17)
target_include_directories(world PRIVATE
  "${CAPSTONE_SOURCE}/include" "${RIVALS}/fadec" "${B}/fadec/include" "${RIVALS}/disarm" "${B}/disarm" "${B}/disarm/include"
  "${RIVALS}/zydis/include" "${RIVALS}/zydis/dependencies/zycore/include" "${B}/zydis" "${B}/zydis/zycore"
  "${RIVALS}/bddisasm/inc" "${RIVALS}/distorm/include")
target_compile_definitions(world PRIVATE ZYDIS_STATIC_BUILD ZYCORE_STATIC_BUILD SUPPORT_64BIT_OFFSET)
target_link_libraries(world PRIVATE capstone_static "${B}/fadec/libfadec.a" "${B}/disarm/libdisarm64.a"
  "${B}/zydis/libZydis.a" "${B}/zydis/zycore/libZycore.a" "${B}/bddisasm/libbddisasm.a" "${B}/distorm/libdistorm3.a"
  "${RIVALS}/target/release/librivals.a" pthread ${CMAKE_DL_LIBS} m)
if(EXISTS "${B}/xed/kit/lib/libxed.a")
  target_compile_definitions(world PRIVATE HAVE_XED)
  target_include_directories(world PRIVATE "${B}/xed/kit/include")
  target_link_libraries(world PRIVATE "${B}/xed/kit/lib/libxed.a")
endif()

# Check public cursor, text, flags and all detail storage outside the timed loop.
find_package(OpenSSL REQUIRED COMPONENTS Crypto)
add_executable(records records.c)
target_link_libraries(records PRIVATE capstone_static OpenSSL::Crypto)
if(CAPSTONE_SOURCE MATCHES "capstone-next$")
  add_executable(stale records.c)
  target_link_libraries(stale PRIVATE capstone_static OpenSSL::Crypto)
  target_compile_definitions(records PRIVATE REPLAY_FRESH=1)
endif()

if(CAPSTONE_SOURCE MATCHES "capstone-perf$")
  target_compile_definitions(records PRIVATE REPLAY_FRESH=1)
endif()

# Separate from the two timed clients: assertions and exhaustive offsets.
add_executable(audit EXCLUDE_FROM_ALL ../audit/compare.cpp)
target_compile_features(audit PRIVATE cxx_std_17)
target_compile_options(audit PRIVATE -UNDEBUG)
target_link_libraries(audit PRIVATE capstone_static "${RIVALS}/target/release/librivals.a" pthread ${CMAKE_DL_LIBS} m)

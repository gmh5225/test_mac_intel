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

# Keep the public Release configuration (including CAPSTONE_BUILD_CSTEST=OFF).
# Build the existing test sources as clients of the shipping static target.
enable_testing()
get_directory_property(defs DIRECTORY "${CAPSTONE_SOURCE}" COMPILE_DEFINITIONS)
set(cases x86_encoding_accuracy mixed_scan x86_scan_batch x86_simple_output x86_x87_environment
          instruction_bytes sstream arm_private_stream aarch64_scan
          ppc_register_syntax riscv_scan_options api mips_single detail_option mapping
          arm_reg_access aarch64_postprocess riscv_mapping_index riscv_instruction_groups x86_apx_evex_arithmetic x86_apx_evex_kmov)
if(CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
  list(APPEND cases x86_x87_environment_hardware)
endif()
foreach(t IN LISTS cases)
  add_executable(${t} "${CAPSTONE_SOURCE}/tests/unit/${t}.c")
  target_link_libraries(${t} PRIVATE capstone_static capstone_build_settings)
  target_include_directories(${t} PRIVATE "${CAPSTONE_SOURCE}/tests/unit/include")
  target_compile_definitions(${t} PRIVATE ${defs})
  add_test(NAME ${t} COMMAND ${t})
endforeach()

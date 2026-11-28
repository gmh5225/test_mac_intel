# The pilot adds one GoogleTest header to the measured test executables.
function(neverd_measure_test_headers)
  if(NEVERD_PILOT_TEST_HEADERS)
    foreach(target NeverDLiftTests NeverDSemanticTests NeverDRegistrationStateTests
                   NeverDSymbolicTests NeverDWindowsProcessTests)
      target_precompile_headers(${target} PRIVATE <gtest/gtest.h>)
    endforeach()
  endif()
endfunction()
cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL neverd_measure_test_headers)

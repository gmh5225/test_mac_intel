set(probe_member "${CMAKE_CURRENT_BINARY_DIR}/capstone-public-member.o")
add_custom_command(
    OUTPUT "${probe_member}"
    COMMAND "@PROBE_PYTHON@" "@PROBE_SCRIPT@" "$<TARGET_FILE:NeverDDecode>" "${probe_member}"
    DEPENDS NeverDDecode "@PROBE_SCRIPT@"
    VERBATIM)
set_source_files_properties("${probe_member}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_executable(capstone-product capstone-product.cpp)
target_link_libraries(capstone-product PRIVATE NeverDDecode)
add_executable(capstone-reference capstone-product.cpp capstone-public.cpp "${probe_member}")
target_link_libraries(capstone-reference PRIVATE NeverDDecode)

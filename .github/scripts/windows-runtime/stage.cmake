    if(WIN32 AND _neverd_python_type STREQUAL "SHARED_LIBRARY")
        add_custom_command(TARGET neverd_shared POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:Python3::Python>" "$<TARGET_FILE_DIR:neverd_shared>"
            COMMENT "Staging the embedded CPython runtime DLL next to NeverD"
            VERBATIM)
    endif()

function(add_doxygen_target target_name doxyfile)
    find_program(DOXYGEN_EXECUTABLE NAMES doxygen)
    if(NOT DOXYGEN_EXECUTABLE)
        message(STATUS "Doxygen not found; ${target_name} target is unavailable")
        return()        
    endif()

    if(NOT EXISTS "${doxyfile}")
        message(FATAL_ERROR "Doxygen configuration file not found: ${doxyfile}")
    endif()

    message(STATUS "Doxygen found: target '${target_name}' available")

    add_custom_target(${target_name}
        COMMAND "${DOXYGEN_EXECUTABLE}" "${doxyfile}"
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Generating documentation with Doxygen"
        VERBATIM
    )
endfunction()

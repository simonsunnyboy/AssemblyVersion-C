set(_DOXYGEN_CMAKE_MODULE_DIR "${CMAKE_CURRENT_LIST_DIR}")

# Creates a target that runs Doxygen with the supplied configuration.
# Prints the errors log after generation when it is nonempty.
# Arguments: target name, Doxyfile path, errors-log path.
function(add_doxygen_target target_name doxyfile errors_file)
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
        COMMAND "${CMAKE_COMMAND}"
            "-DDOXYGEN_ERRORS_FILE=${errors_file}"
            -P "${_DOXYGEN_CMAKE_MODULE_DIR}/print_doxygen_errors.cmake"
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Generating documentation with Doxygen"
        VERBATIM
    )
endfunction()

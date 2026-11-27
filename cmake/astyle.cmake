# Creates a target that formats C/C++ source files with AStyle.
# Recursively collects matching files from the supplied source directories.
# Arguments: target name, followed by one or more source directory paths.
function(add_astyle_format_target target_name)
    find_program(ASTYLE_EXECUTABLE NAMES astyle)
    if(NOT ASTYLE_EXECUTABLE)
        message(STATUS "AStyle not found; ${target_name} target is unavailable")
        return()
    endif()

    set(format_sources)
    foreach(source_directory IN LISTS ARGN)
        file(GLOB_RECURSE directory_sources
            "${source_directory}/*.c"
            "${source_directory}/*.cpp"
            "${source_directory}/*.h"
            "${source_directory}/*.hpp"
        )
        list(APPEND format_sources ${directory_sources})
    endforeach()

    if(NOT format_sources)
        message(STATUS "No C/C++ sources found; ${target_name} target is unavailable")
        return()
    endif()

    message(STATUS "astyle found: target '${target_name}' available")

    add_custom_target(${target_name}
        COMMAND "${ASTYLE_EXECUTABLE}" ${format_sources}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Formatting C/C++ sources with AStyle"
        VERBATIM
    )
endfunction()

if(NOT PROJECT_NAME)
    cmake_minimum_required(VERSION 3.10)
    project(AssemblyVersion)
    set(ASSEMBLYVERSION_STANDALONE_PROJECT ON)
endif()

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(AssemblyVersion
    src/assembly-version.c
)

if(ASSEMBLYVERSION_STANDALONE_PROJECT)
    message(STATUS "Enabling unit tests")
    enable_testing()
    add_subdirectory(test)

    find_program(ASTYLE_EXECUTABLE NAMES astyle)
    if(ASTYLE_EXECUTABLE)
        file(GLOB_RECURSE ASSEMBLYVERSION_FORMAT_SOURCES
            "${PROJECT_SOURCE_DIR}/include/*.c"
            "${PROJECT_SOURCE_DIR}/include/*.h"
            "${PROJECT_SOURCE_DIR}/src/*.c"
            "${PROJECT_SOURCE_DIR}/src/*.h"
            "${PROJECT_SOURCE_DIR}/test/*.c"
            "${PROJECT_SOURCE_DIR}/test/*.h"
        )
        add_custom_target(format
            COMMAND ${ASTYLE_EXECUTABLE}
            ${ASSEMBLYVERSION_FORMAT_SOURCES}
            WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
            COMMENT "Formatting C sources with AStyle"
            VERBATIM
        )
    else()
        message(STATUS "AStyle not found; format target is unavailable")
    endif()
endif()

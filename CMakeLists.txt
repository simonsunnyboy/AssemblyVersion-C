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

    include(cmake/astyle.cmake)
    add_astyle_format_target(format
        "${PROJECT_SOURCE_DIR}/include"
        "${PROJECT_SOURCE_DIR}/src"
        "${PROJECT_SOURCE_DIR}/test"
    )

    include(cmake/doxygen.cmake)
    add_doxygen_target(doxygen
        "${PROJECT_SOURCE_DIR}/Doxyfile"
        "${PROJECT_SOURCE_DIR}/doc/Doxygen-errors.txt"
    )
endif()

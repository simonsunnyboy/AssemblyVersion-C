if(NOT PROJECT_NAME)
    cmake_minimum_required(VERSION 3.10)
    project(AssemblyVersion)
    set(ASSEMBLYVERSION_ENABLE_UNITTEST ON)
endif()

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(AssemblyVersion
    src/assembly-version.c
)

if(ASSEMBLYVERSION_ENABLE_UNITTEST)
    message(STATUS "Enabling unit tests")
    enable_testing()
    add_subdirectory(test)
endif()
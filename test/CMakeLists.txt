add_executable(test_assembly_version
    test_assembly_version.c
)
target_link_libraries(test_assembly_version AssemblyVersion)

add_test(NAME AssemblyVersionTest COMMAND test_assembly_version)
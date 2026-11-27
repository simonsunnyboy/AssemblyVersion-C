#include <stdio.h>
#include "assembly-version/assembly-version.h"

int main(void) {
    int major = 1, minor = 0, build, revision;
    compute_assembly_version(major, minor, &build, &revision);
    printf("Assembly Version: %d.%d.%d.%d\n", major, minor, build, revision);
    return 0;
}

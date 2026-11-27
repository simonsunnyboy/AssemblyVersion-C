#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include "assembly-version/assembly-version.h"

int main(void) 
{
    int32_t major = 1, minor = 0, build, revision;
    compute_assembly_version(major, minor, &build, &revision);
    printf("Assembly Version: %" PRId32 ".%" PRId32 ".%" PRId32 ".%" PRId32 "\n",
           major, minor, build, revision);
    return 0;
}

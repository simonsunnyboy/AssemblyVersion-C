#ifndef ASSEMBLY_VERSION_H
#define ASSEMBLY_VERSION_H

#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

void compute_assembly_version(int32_t major, int32_t minor, int32_t *build, int32_t *revision);

#if defined(__cplusplus)
}
#endif

#endif
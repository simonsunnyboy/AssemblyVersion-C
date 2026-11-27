#ifndef ASSEMBLY_VERSION_H
#define ASSEMBLY_VERSION_H

#include <stdint.h>

void compute_assembly_version(int32_t major, int32_t minor, int32_t *build, int32_t *revision);

#endif
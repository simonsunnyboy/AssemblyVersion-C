/**
 * @addtogroup AssemblyVersion
 * @{
 * @file assembly-version.h
 * @brief Header file for assembly version computation.
 *
 * This file contains functions to compute assembly versions,
 * including generating build and revision numbers based on current date and time.
 *
 * @author Matthias Arndt <marndt@final-memory.org>
 * @copyright The MIT License (MIT)
 *
 * Copyright (c) 2026 Matthias Arndt <marndt@final-memory.org>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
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

/**
 * @}
 */

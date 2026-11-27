/**
 * @file test_assembly_version.c
 * @brief Test program for assembly version computation.
 *
 * This file contains tests for the assembly version computation functions.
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

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include "assembly-version/assembly-version.h"

int main ( void )
{
	int32_t major = 1, minor = 0, build, revision;
	AssemblyVersion_computeTimestamp ( ( time_t ) 946684802, &build, &revision );

	if ( build != 0 || revision != 1 )
	{
		fprintf ( stderr,
		          "Timestamp computation failed: expected build=0, revision=1; got build=%" PRId32
		          ", revision=%" PRId32 "\n",
		          build, revision );
		return 1;
	}

	AssemblyVersion_compute ( &build, &revision );
	printf ( "Assembly Version: %" PRId32 ".%" PRId32 ".%" PRId32 ".%" PRId32 "\n",
	         major, minor, build, revision );
	return 0;
}

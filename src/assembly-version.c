/**
 * @addtogroup AssemblyVersion
 * @{
 * @file assembly-version.c
 * @brief implements assembly version computation.
 *
 * This file implements functions to compute assembly versions,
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

#include "assembly-version/assembly-version.h"
#include <stdint.h>
#include <time.h>

/**
 * @brief Checks if a year is a leap year
 * @param[in] year The year to check
 * @return 1 if the year is a leap year, 0 otherwise
 */
static int32_t is_leap ( int32_t year )
{
	return ( year % 4 == 0 && year % 100 != 0 ) || ( year % 400 == 0 );
}

/**
 * @brief Gets the number of days in a month
 * @param[in] year The year
 * @param[in] month The month (0-based)
 * @return The number of days in the specified month
 */
static int32_t getNrDaysInMonth ( int32_t year, int32_t month )
{
	static const int32_t mdays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

	if ( month == 1 && is_leap ( year ) ) return 29; // February in leap years

	return mdays[month];
}

/**
 * @brief Calculates the number of days since 2000-01-01 UTC
 * @param[in] utc_tm Pointer to the UTC time structure
 * @return The number of days since 2000-01-01 UTC
 */
static int32_t computeDaysSince2000 ( struct tm *utc_tm )
{
	int32_t year  = utc_tm->tm_year + 1900;
	int32_t month = utc_tm->tm_mon;   // 0-based
	int32_t day   = utc_tm->tm_mday;  // 1-based
	int32_t days = 0;

	// Add full years
	for ( int32_t y = 2000; y < year; ++y )
	{
		days += is_leap ( y ) ? 366 : 365;
	}

	// Add full months of current year
	for ( int32_t m = 0; m < month; ++m )
	{
		days += getNrDaysInMonth ( year, m );
	}

	// Add days in current month (minus 1 because 2000-01-01 is day 0)
	days += ( day - 1 );
	return days;
}

/** @internal see assembler-version.h  */
void AssemblyVersion_computeTimestamp ( time_t timestamp, int32_t *build, int32_t *revision )
{
	struct tm utc_tm;
#if defined(_WIN32)
	gmtime_s ( &utc_tm, &timestamp );
#else
	gmtime_r ( &timestamp, &utc_tm );
#endif
	*build = computeDaysSince2000 ( &utc_tm );
	// Revision: seconds since UTC midnight / 2
	int32_t seconds_since_midnight =
	    utc_tm.tm_hour * 3600 + utc_tm.tm_min * 60 + utc_tm.tm_sec;
	*revision = seconds_since_midnight / 2;
}

/** @internal see assembler-version.h  */
void AssemblyVersion_compute ( int32_t *build, int32_t *revision )
{
	AssemblyVersion_computeTimestamp ( time ( NULL ), build, revision );
}

/**
 * @}
 */

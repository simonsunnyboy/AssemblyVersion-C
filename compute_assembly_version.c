
#include <stdio.h>
#include <time.h>

// Leap year check
static int is_leap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Days in month
static int month_days(int year, int month) {
    static const int mdays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 1 && is_leap(year)) return 29; // February in leap years
    return mdays[month];
}

// Days since 2000-01-01 UTC
static int days_since_2000(struct tm *utc_tm) {
    int year  = utc_tm->tm_year + 1900;
    int month = utc_tm->tm_mon;   // 0-based
    int day   = utc_tm->tm_mday;  // 1-based

    int days = 0;

    // Add full years
    for (int y = 2000; y < year; ++y) {
        days += is_leap(y) ? 366 : 365;
    }

    // Add full months of current year
    for (int m = 0; m < month; ++m) {
        days += month_days(year, m);
    }

    // Add days in current month (minus 1 because 2000-01-01 is day 0)
    days += (day - 1);

    return days;
}

void compute_dotnet_version(int major, int minor, int *build, int *revision) {
    time_t now = time(NULL);

    // Use UTC for build
    struct tm utc_tm;
#if defined(_WIN32)
    gmtime_s(&utc_tm, &now);
#else
    gmtime_r(&now, &utc_tm);
#endif
    *build = days_since_2000(&utc_tm);

	// Revision: seconds since UTC midnight / 2
	#if defined(_WIN32)
		gmtime_s(&utc_tm, &now);
	#else
		gmtime_r(&now, &utc_tm);
	#endif
	int seconds_since_midnight =
		utc_tm.tm_hour * 3600 + utc_tm.tm_min * 60 + utc_tm.tm_sec;
    *revision = seconds_since_midnight / 2;
}

int main(void) {
    int major = 1, minor = 0, build, revision;
    compute_dotnet_version(major, minor, &build, &revision);
    printf("Assembly Version: %d.%d.%d.%d\n", major, minor, build, revision);
    return 0;
}


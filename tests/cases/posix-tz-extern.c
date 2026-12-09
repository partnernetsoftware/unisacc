#include <time.h>

const char *tz_consumer(void) {
    time_t t = 1704067200;
    struct tm local;
    if (!localtime_r(&t, &local)) return 0;
    if (local.tm_gmtoff != 12615 || local.tm_isdst || local.tm_hour != 3 ||
        local.tm_min != 30 || local.tm_sec != 15) return 0;
    return local.tm_zone;
}

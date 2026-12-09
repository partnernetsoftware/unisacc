#include <time.h>

/* This unit owns the runtime storage. Only the other unit loads the zone first. */
const char *tz_consumer(void);

int main(void) {
    const char *consumer = tz_consumer();
    time_t t = 1719792000;
    struct tm local;
    if (!consumer || !localtime_r(&t, &local)) return 10;
    if (local.tm_gmtoff != 12615 || local.tm_isdst || local.tm_hour != 3 ||
        local.tm_min != 30 || local.tm_sec != 15) return 11;
    if (consumer != local.tm_zone) return 12;
    if (consumer[0] != 'X' || consumer[1] != 'S' || consumer[2] != 'T' || consumer[3]) return 13;
    return mktime(&local) == t ? 0 : 14;
}

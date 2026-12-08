#include <time.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    time_t ticks[] = {1704067200, 1719792000};
    const char *utc_text[] = {"2024-01-01 00:00:00 +0000 UTC", "2024-07-01 00:00:00 +0000 UTC"};
    struct tm local, utc;
    char text[80], universal[64];
    const char *saved = 0;
    int i;
    if (argc != 4) return 10;
    for (i = 0; i < 2; i++) {
        const char *want = argv[i + 1];
        if (!localtime_r(&ticks[i], &local) || !gmtime_r(&ticks[i], &utc)) return 11;
        if (!strftime(text, sizeof text, "%Y-%m-%d %H:%M:%S %z %Z", &local) ||
            !strftime(universal, sizeof universal, "%Y-%m-%d %H:%M:%S %z %Z", &utc)) return 12;
        if (strcmp(text, want) || local.tm_isdst != argv[3][i] - '0' ||
            strcmp(universal, utc_text[i]) || utc.tm_isdst) {
            fprintf(stderr, "date=%s dst=%d UTC=%s; wanted %s dst=%c\n",
                    text, local.tm_isdst, universal, want, argv[3][i]);
            return 20 + i;
        }
        if (!i) saved = local.tm_zone;
        if (mktime(&local) != ticks[i]) return 30 + i;
    }
    return saved && strcmp(saved, argv[1] + 26) == 0 ? 0 : 40;
}

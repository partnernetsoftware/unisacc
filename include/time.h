/* <time.h> for the unisa C subset: the types and the arithmetic, not the
 * clock.  `time` and `clock` need a system call the catalog does not carry
 * on every target (macOS has no clock_gettime syscall -- the abi audit
 * [A-51] found the number that used to stand in for it), so they are not
 * declared here: a program that calls them is refused at compile time
 * rather than handed a made-up time. */
#ifndef _UNISA_TIME_H
#define _UNISA_TIME_H
#include <stddef.h>
#include <sys/_word.h>   /* LLP64: times, offsets and host slots are the 8-byte __u_word */
#define NULL 0
#define CLOCKS_PER_SEC 1000000
#ifndef _UNISA_TIME_T
#define _UNISA_TIME_T
typedef __u_word time_t;
#endif
typedef __u_word clock_t;
#include <sys/_timespec.h>
#include <sys/_ret.h>
/* clock_gettime / nanosleep: Linux uses system calls; Darwin uses the
   libSystem clock_gettime export (macOS 10.12+), including its monotonic clock.
   Windows retains the bundled compatibility implementation. */
typedef int clockid_t;
/* BEGIN generated clock targets */
/* Generated from exec/facts/clock-targets.tsv; do not edit.
 * Windows numbers are unisa compatibility values, not native clock IDs. */
#define CLOCK_REALTIME 0
#if defined(__APPLE__)
#define CLOCK_MONOTONIC 6
#elif defined(_WIN32)
#define CLOCK_MONOTONIC 1
#else
#define CLOCK_MONOTONIC 1
#endif
/* END generated clock targets */
#if !__UNISA_FTRIM_LIBC || __UN_clock_gettime
static int clock_gettime(clockid_t __u_c, struct timespec *__u_ts) {
    __u_word __u_r;
#ifdef _WIN32
    static __u_word __u_ft; static __u_word __u_qc; static __u_word __u_qf; static __u_word __u_freq;
    unsigned int __u_t[2]; __u_word __u_v;
    if (__u_c == CLOCK_REALTIME) {            /* GetSystemTimePreciseAsFileTime */
        if (!__u_ft) __u_ft = _ux_sym("GetSystemTimePreciseAsFileTime");
        __u_t[0] = 0; __u_t[1] = 0; _ux_call(__u_ft, (__u_word)__u_t, 0, 0, 0);
        __u_v = (((__u_word)__u_t[1] << 32) | (__u_word)__u_t[0]) - 116444736000000000L;
        __u_ts->tv_sec = __u_v / 10000000L; __u_ts->tv_nsec = (long)((__u_v % 10000000L) * 100);
        return 0;
    }
    if (__u_c != CLOCK_MONOTONIC) return (int)_unisa_ret(0 - 22);
    if (!__u_qc) { __u_qc = _ux_sym("QueryPerformanceCounter"); __u_qf = _ux_sym("QueryPerformanceFrequency"); }
    if (!__u_freq) { _ux_call(__u_qf, (__u_word)&__u_freq, 0, 0, 0); if (__u_freq <= 0) __u_freq = 1; }
    __u_r = 0; _ux_call(__u_qc, (__u_word)&__u_r, 0, 0, 0);
    __u_ts->tv_sec = __u_r / __u_freq; __u_ts->tv_nsec = (long)((__u_r % __u_freq) * 1000000000L / __u_freq);
    return 0;
#elif defined(__APPLE__)
    /* Host ABI: int clock_gettime(clockid_t, struct timespec *).
       Integer/pointer slots use the existing native hostcall bridge; narrow
       its result to int before returning (host -1 is not a syscall errno).
       Resolve in libSystem explicitly, never in this bundled static shim. */
    static __u_word __u_libsystem; static __u_word __u_clock_gettime;
    static __u_word __u_error;
    int __u_status; int *__u_host_errno;
    __u_word __u_args[10] = {0};
    if (!__u_libsystem) {
        __u_args[0] = (__u_word)"/usr/lib/libSystem.B.dylib"; __u_args[1] = 2;
        __u_libsystem = __hostcall(__hostaddr0(), __u_args);
        if (!__u_libsystem) return (int)_unisa_ret(0 - ENOSYS);
    }
    if (!__u_clock_gettime) {
        __u_args[0] = __u_libsystem; __u_args[1] = (__u_word)"clock_gettime";
        __u_clock_gettime = __hostcall(__hostaddr1(), __u_args);
        if (!__u_clock_gettime) return (int)_unisa_ret(0 - ENOSYS);
    }
    /* Host ABI: int *__error(void). Resolve before clock_gettime so a
       missing errno accessor fails explicitly without invoking the clock. */
    if (!__u_error) {
        __u_args[0] = __u_libsystem; __u_args[1] = (__u_word)"__error";
        __u_error = __hostcall(__hostaddr1(), __u_args);
        if (!__u_error) return (int)_unisa_ret(0 - ENOSYS);
    }
    __u_args[0] = (__u_word)__u_c; __u_args[1] = (__u_word)__u_ts;
    __u_status = (int)__hostcall(__u_clock_gettime, __u_args);
    if (__u_status == -1) {
        __u_args[0] = 0; __u_args[1] = 0;
        __u_host_errno = (int *)__hostcall(__u_error, __u_args);
        if (!__u_host_errno) return (int)_unisa_ret(0 - ENOSYS);
        errno = *__u_host_errno;
    }
    return __u_status;
#elif defined(__x86_64__)
    __u_r = __syscall6(228, __u_c, (__u_word)__u_ts, 0, 0, 0);
    return (int)_unisa_ret(__u_r);
#else
    __u_r = __syscall6(113, __u_c, (__u_word)__u_ts, 0, 0, 0);
    return (int)_unisa_ret(__u_r);
#endif
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN_nanosleep
static int nanosleep(const struct timespec *__u_q, struct timespec *__u_rem) {
    if (__u_q->tv_nsec < 0 || __u_q->tv_nsec > 999999999) return (int)_unisa_ret(0 - 22);
    if (__u_rem) { __u_rem->tv_sec = 0; __u_rem->tv_nsec = 0; }
    return (int)_unisa_ret(_unisa_nanosleep(__u_q));
}
#endif
struct tm {
    int tm_sec; int tm_min; int tm_hour; int tm_mday; int tm_mon;
    int tm_year; int tm_wday; int tm_yday; int tm_isdst;
#ifndef _WIN32
    long tm_gmtoff; const char *tm_zone;   /* the host libc's layout (glibc and macOS): -run forwarding writes them (R19-10) */
#endif
};
/* time (0.0.18 R18-5): seconds from gettimeofday on Linux and macOS (the
   clock note above still holds for clock; Windows has no time yet) */
#if !__UNISA_FTRIM_LIBC || __UN_time
static time_t time(time_t *__u_t) {
#ifdef _WIN32
    static __u_word __u_f; unsigned int __u_ft[2]; __u_word __u_s;   /* GetSystemTimeAsFileTime */
    if (!__u_f) __u_f = _ux_sym("GetSystemTimeAsFileTime");
    __u_ft[0] = 0; __u_ft[1] = 0; _ux_call(__u_f, (__u_word)__u_ft, 0, 0, 0);
    __u_s = _ux_ft2unix(__u_ft);
    if (__u_t) *__u_t = __u_s;
    return __u_s;
#else
    __u_word __u_tv[2]; __u_word __u_r;
    __u_tv[0] = 0; __u_tv[1] = 0;
    __u_r = __gettimeofday((char *)__u_tv, 0, 0);
    if (__u_r < 0) return (time_t)(0 - 1);
    if (__u_t) *__u_t = __u_tv[0];
    return __u_tv[0];
#endif
}
#endif
/* ---- broken-down time (0.0.19, dsh): gmtime/localtime/mktime/strftime in C.
   localtime reads TZif data (RFC 8536), or a fixed POSIX rule such as
   "XST-3:30" if the plain TZ value does not select a TZif file.
   TZ unset -> /etc/localtime; TZ "" / "UTC" / "GMT" -> UTC; ":Name" or
   "Name" -> /usr/share/zoneinfo/Name; "/path" -> that file.
   POSIX DST rules and TZif footer rules are not evaluated. Transitions
   after the table's last one use the last type.
   The C locale only.
   Windows (0.0.21 batch 2): the same arithmetic; localtime takes the offset
   from GetTimeZoneInformation -- the system's CURRENT bias (standard or
   daylight, whichever is in effect now) is applied to every time, so dates
   on the other side of a DST change are off by the DST delta; TZ is not
   read.  struct tm has no tm_gmtoff/tm_zone there: %Z prints "UTC" for a
   zero offset and "" otherwise, %z the current bias. */
#if !__UNISA_FTRIM_LIBC || __UN__unisa_days_from_civil
static __u_word _unisa_days_from_civil(__u_word y, int m, int d) {
    __u_word era; __u_word yoe; __u_word doy; __u_word doe;
    y = y - (m <= 2); era = (y >= 0 ? y : y - 399) / 400;
    yoe = y - era * 400; doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_civil
static void _unisa_civil(__u_word z, __u_word *py, int *pm, int *pd) {
    __u_word era; __u_word doe; __u_word yoe; __u_word doy; __u_word mp; __u_word y; int m;
    z = z + 719468; era = (z >= 0 ? z : z - 146096) / 146097;
    doe = z - era * 146097; yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = yoe + era * 400; doy = doe - (365 * yoe + yoe / 4 - yoe / 100); mp = (5 * doy + 2) / 153;
    *pd = (int)(doy - (153 * mp + 2) / 5 + 1); m = (int)(mp < 10 ? mp + 3 : mp - 9);
    *pm = m; *py = y + (m <= 2);
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_leap
static int _unisa_leap(__u_word y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_fill
static struct tm *_unisa_fill(__u_word t, __u_word off, int dst, const char *zone, struct tm *r) {
    __u_word days; __u_word sec; __u_word y; int m; int d; static int cum[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    t = t + off; days = t / 86400; sec = t % 86400; if (sec < 0) { sec = sec + 86400; days = days - 1; }
    _unisa_civil(days, &y, &m, &d);
    r->tm_sec = (int)(sec % 60); r->tm_min = (int)(sec / 60 % 60); r->tm_hour = (int)(sec / 3600);
    r->tm_mday = d; r->tm_mon = m - 1; r->tm_year = (int)(y - 1900);
    r->tm_wday = (int)((days % 7 + 11) % 7);          /* 1970-01-01 was a Thursday */
    r->tm_yday = cum[m - 1] + d - 1 + (m > 2 && _unisa_leap(y));
    r->tm_isdst = dst;
#ifndef _WIN32
    r->tm_gmtoff = off; r->tm_zone = zone;
#endif
    return r;
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN_gmtime_r
static struct tm *gmtime_r(const time_t *__u_t, struct tm *__u_r) { return _unisa_fill((__u_word)*__u_t, 0, 0, "UTC", __u_r); }
#endif
#if defined(RT_UNIT)
struct tm _unisa_tmbuf;
#elif defined(RT_EXTERN)
extern struct tm _unisa_tmbuf;
#else
static struct tm _unisa_tmbuf;
#endif
#if !__UNISA_FTRIM_LIBC || __UN_gmtime
static struct tm *gmtime(const time_t *__u_t) { return gmtime_r(__u_t, &_unisa_tmbuf); }
#endif
/* The zone is loaded once: 0 not loaded, 1 TZif, 2 UTC, 3 fixed rule. */
#if defined(RT_UNIT)
unsigned char _unisa_tz[65536]; __u_word _unisa_tzn; int _unisa_tzstate;
#elif defined(RT_EXTERN)
extern unsigned char _unisa_tz[65536]; extern __u_word _unisa_tzn; extern int _unisa_tzstate;
#else
static unsigned char _unisa_tz[65536]; static __u_word _unisa_tzn; static int _unisa_tzstate;
#endif
#ifndef _WIN32
struct _unisa_fixed_zone { int off; char name[33]; };
#if defined(RT_UNIT)
struct _unisa_fixed_zone _unisa_fixed_tz;
#elif defined(RT_EXTERN)
extern struct _unisa_fixed_zone _unisa_fixed_tz;
#else
static struct _unisa_fixed_zone _unisa_fixed_tz;
#endif
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_be
static __u_word _unisa_be(const unsigned char *p, int n) { __u_word v; int k; v = 0; k = 0; while (k < n) { v = (v << 8) | p[k]; k = k + 1; } if (n == 4 && (v & 0x80000000L)) v = v - 4294967296L; return v; }
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_envget
static char *_unisa_envget(const char *nm) {
    int k; int i; char *e; k = __argc() + 1;
    while ((e = __argv(k)) != 0) { i = 0; while (nm[i] && e[i] == nm[i]) i = i + 1; if (nm[i] == 0 && e[i] == 61) return e + i + 1; k = k + 1; }
    return 0;
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_tzload
static void _unisa_tzload(void) {
    char path[512]; char *tz; __u_word fd; int q; char *pre;
    if (_unisa_tzstate) return;
#ifdef _WIN32
    _unisa_tzstate = 2; (void)path; (void)tz; (void)fd; (void)q; (void)pre;
#else
    const char *s;
    int n, b, e, i, c, quoted, sign, part, value, first, off;
    _unisa_tzstate = 2; tz = _unisa_envget("TZ");
    s = tz && *tz != ':' && *tz != '/' ? tz : 0;
    if (tz == 0) tz = "/etc/localtime";
    else {
        if (*tz == 58) tz = tz + 1;
        if (*tz == 0 || (tz[0] == 85 && tz[1] == 84 && tz[2] == 67 && tz[3] == 0) || (tz[0] == 71 && tz[1] == 77 && tz[2] == 84 && tz[3] == 0)) return;
    }
    q = 0;
    if (*tz != 47) { pre = "/usr/share/zoneinfo/"; while (*pre) { path[q] = *pre; q = q + 1; pre = pre + 1; } }
    while (*tz && q < 500) { if (tz[0] == 46 && tz[1] == 46) return; path[q] = *tz; q = q + 1; tz = tz + 1; }
    path[q] = 0;
    fd = __open(path, 0, 0);
    if (fd >= 0) {
        _unisa_tzn = __read(fd, (char *)_unisa_tz, 65536); __close(fd);
        if (_unisa_tzn >= 44 && _unisa_tz[0] == 84 && _unisa_tz[1] == 90 && _unisa_tz[2] == 105 && _unisa_tz[3] == 102) {
            _unisa_tzstate = 1; return;
        }
    }
    /* A fixed rule is the last fallback. Commit only after validating the whole rule. */
    if (!s) return;
    n = 0; while (n <= 256 && s[n]) n = n + 1;
    if (n > 256) return;
    quoted = n > 0 && s[0] == '<';
    b = quoted; i = b;
    while (i < n) {
        c = s[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
              (quoted && ((c >= '0' && c <= '9') || c == '+' || c == '-')))) break;
        if (i - b == 32) return;
        i = i + 1;
    }
    e = i;
    if (e - b < 3) return;
    if (quoted) {
        if (i == n || s[i] != '>') return;
        i = i + 1;
    }
    sign = -1;
    if (i < n && (s[i] == '+' || s[i] == '-')) {
        if (s[i] == '-') sign = 1;
        i = i + 1;
    }
    off = 0; part = 0;
    for (;;) {
        first = i; value = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            value = value * 10 + s[i] - '0';
            if (value > (part == 0 ? 24 : 59)) return;
            i = i + 1;
        }
        if (i == first) return;
        off = off + value * (part == 0 ? 3600 : (part == 1 ? 60 : 1));
        if (i == n) break;
        if (part == 2 || s[i] != ':') return;
        i = i + 1; part = part + 1;
    }
    for (i = 0; i < e - b; i++) _unisa_fixed_tz.name[i] = s[b + i];
    _unisa_fixed_tz.name[i] = 0;
    _unisa_fixed_tz.off = sign * off;
    _unisa_tzstate = 3;
#endif
}
#endif
/* offset, dst and abbreviation in effect at UTC time t */
#if !__UNISA_FTRIM_LIBC || __UN__unisa_tzat
static __u_word _unisa_tzat(__u_word t, int *dst, const char **zone) {
    unsigned char *h; __u_word isut; __u_word isstd; __u_word leap; __u_word tc; __u_word ty; __u_word ch; int tsz; __u_word p; __u_word i; __u_word idx; unsigned char *tt;
#ifdef _WIN32
    static __u_word __u_gz; int __u_ti[43]; __u_word __u_k; __u_word __u_b;   /* TIME_ZONE_INFORMATION, 172 bytes */
    if (!__u_gz) __u_gz = _ux_sym("GetTimeZoneInformation");
    __u_ti[0] = 0; __u_ti[21] = 0; __u_ti[42] = 0;
    __u_k = _ux_call(__u_gz, (__u_word)__u_ti, 0, 0, 0) & 0xFFFFFFFFL;
    __u_b = __u_ti[0] + (__u_k == 2 ? __u_ti[42] : (__u_k == 1 ? __u_ti[21] : 0));   /* Bias + DaylightBias / StandardBias, minutes */
    *dst = __u_k == 2; *zone = __u_b == 0 ? "UTC" : "";
    (void)t; (void)h; (void)isut; (void)isstd; (void)leap; (void)tc; (void)ty; (void)ch; (void)tsz; (void)p; (void)i; (void)idx; (void)tt;
    return 0 - __u_b * 60;
#endif
    _unisa_tzload(); *dst = 0; *zone = "UTC";
#ifndef _WIN32
    if (_unisa_tzstate == 3) { *zone = _unisa_fixed_tz.name; return _unisa_fixed_tz.off; }
#endif
    if (_unisa_tzstate != 1) return 0;
    h = _unisa_tz; tsz = 4;
    isut = _unisa_be(h + 20, 4); isstd = _unisa_be(h + 24, 4); leap = _unisa_be(h + 28, 4); tc = _unisa_be(h + 32, 4); ty = _unisa_be(h + 36, 4); ch = _unisa_be(h + 40, 4);
    if (h[4] >= 50) {                                   /* version 2+: use the 64-bit section */
        p = 44 + tc * 5 + ty * 6 + ch + leap * 8 + isstd + isut;
        if (p + 44 > _unisa_tzn) return 0;
        h = _unisa_tz + p; tsz = 8;
        isut = _unisa_be(h + 20, 4); isstd = _unisa_be(h + 24, 4); leap = _unisa_be(h + 28, 4); tc = _unisa_be(h + 32, 4); ty = _unisa_be(h + 36, 4); ch = _unisa_be(h + 40, 4);
    }
    if (ty <= 0 || (h - _unisa_tz) + 44 + tc * (tsz + 1) + ty * 6 + ch > _unisa_tzn) return 0;
    idx = 0 - 1; i = 0;
    while (i < tc) { if (_unisa_be(h + 44 + i * tsz, tsz) <= t) idx = h[44 + tc * tsz + i]; else break; i = i + 1; }
    if (idx < 0) { idx = 0; i = 0; while (i < ty) { if (h[44 + tc * (tsz + 1) + i * 6 + 4] == 0) { idx = i; break; } i = i + 1; } }
    if (idx >= ty) return 0;
    tt = h + 44 + tc * (tsz + 1) + idx * 6;
    *dst = tt[4];
    if (tt[5] < ch) *zone = (const char *)(h + 44 + tc * (tsz + 1) + ty * 6 + tt[5]);
    return _unisa_be(tt, 4);
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN_localtime_r
static struct tm *localtime_r(const time_t *__u_t, struct tm *__u_r) {
    int dst; const char *zone; __u_word off;
    off = _unisa_tzat((__u_word)*__u_t, &dst, &zone);
    return _unisa_fill((__u_word)*__u_t, off, dst, zone, __u_r);
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN_localtime
static struct tm *localtime(const time_t *__u_t) { return localtime_r(__u_t, &_unisa_tmbuf); }
#endif
#if !__UNISA_FTRIM_LIBC || __UN_mktime
static time_t mktime(struct tm *__u_tm) {
    __u_word y; __u_word m; __u_word days; __u_word t; __u_word off; int dst; const char *zone;
    m = __u_tm->tm_mon; y = __u_tm->tm_year + 1900L + m / 12; m = m % 12; if (m < 0) { m = m + 12; y = y - 1; }
    days = _unisa_days_from_civil(y, (int)m + 1, 1) + __u_tm->tm_mday - 1;
    t = days * 86400 + __u_tm->tm_hour * 3600L + __u_tm->tm_min * 60L + __u_tm->tm_sec;
    off = _unisa_tzat(t, &dst, &zone); off = _unisa_tzat(t - off, &dst, &zone);
    t = t - off;
    localtime_r((time_t *)&t, __u_tm);
    return (time_t)t;
}
#endif
static const char *_unisa_wday[7] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
static const char *_unisa_mon[12] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
#if !__UNISA_FTRIM_LIBC || __UN__unisa_put
static size_t _unisa_put(char *s, size_t max, size_t n, const char *t, int k) { int i; i = 0; while (i < k && t[i]) { if (n + 1 < max) s[n] = t[i]; n = n + 1; i = i + 1; } return n; }
#endif
#if !__UNISA_FTRIM_LIBC || __UN__unisa_num
static size_t _unisa_num(char *s, size_t max, size_t n, __u_word v, int w, int pad) {
    char d[24]; int k; int neg; neg = v < 0; if (neg) v = 0 - v; k = 0;
    do { d[k] = (char)(48 + v % 10); v = v / 10; k = k + 1; } while (v > 0);
    while (k < w) { d[k] = (char)pad; k = k + 1; }
    if (neg) { if (n + 1 < max) s[n] = 45; n = n + 1; }
    while (k > 0) { k = k - 1; if (n + 1 < max) s[n] = d[k]; n = n + 1; }
    return n;
}
#endif
#if !__UNISA_FTRIM_LIBC || __UN_strftime
static size_t strftime(char *__u_s, size_t __u_max, const char *__u_f, const struct tm *__u_tm) {
    size_t n; int c; __u_word y;
    n = 0; y = __u_tm->tm_year + 1900L;
    while (*__u_f) {
        if (*__u_f != 37) { if (n + 1 < __u_max) __u_s[n] = *__u_f; n = n + 1; __u_f = __u_f + 1; continue; }
        __u_f = __u_f + 1; c = *__u_f; if (c == 0) break; __u_f = __u_f + 1;
        if (c == 69 || c == 79) { c = *__u_f; if (c == 0) break; __u_f = __u_f + 1; }   /* %E, %O: C locale */
        if (c == 89) n = _unisa_num(__u_s, __u_max, n, y, 1, 48);
        else if (c == 67) n = _unisa_num(__u_s, __u_max, n, y / 100, 2, 48);
        else if (c == 121) n = _unisa_num(__u_s, __u_max, n, (y % 100 + 100) % 100, 2, 48);
        else if (c == 109) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_mon + 1, 2, 48);
        else if (c == 100) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_mday, 2, 48);
        else if (c == 101) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_mday, 2, 32);
        else if (c == 72) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_hour, 2, 48);
        else if (c == 73) n = _unisa_num(__u_s, __u_max, n, (__u_tm->tm_hour + 11) % 12 + 1, 2, 48);
        else if (c == 77) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_min, 2, 48);
        else if (c == 83) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_sec, 2, 48);
        else if (c == 106) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_yday + 1, 3, 48);
        else if (c == 117) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_wday == 0 ? 7 : __u_tm->tm_wday, 1, 48);
        else if (c == 119) n = _unisa_num(__u_s, __u_max, n, __u_tm->tm_wday, 1, 48);
        else if (c == 97) n = _unisa_put(__u_s, __u_max, n, _unisa_wday[__u_tm->tm_wday % 7], 3);
        else if (c == 65) n = _unisa_put(__u_s, __u_max, n, _unisa_wday[__u_tm->tm_wday % 7], 99);
        else if (c == 98 || c == 104) n = _unisa_put(__u_s, __u_max, n, _unisa_mon[__u_tm->tm_mon % 12], 3);
        else if (c == 66) n = _unisa_put(__u_s, __u_max, n, _unisa_mon[__u_tm->tm_mon % 12], 99);
        else if (c == 112) n = _unisa_put(__u_s, __u_max, n, __u_tm->tm_hour < 12 ? "AM" : "PM", 2);
        else if (c == 110) n = _unisa_put(__u_s, __u_max, n, "\n", 1);
        else if (c == 116) n = _unisa_put(__u_s, __u_max, n, "\t", 1);
        else if (c == 37) n = _unisa_put(__u_s, __u_max, n, "%", 1);
#ifdef _WIN32
        else if (c == 90 || c == 122) { int __u_dz; const char *__u_z; __u_word o; o = _unisa_tzat(0, &__u_dz, &__u_z);
            if (c == 90) n = _unisa_put(__u_s, __u_max, n, __u_z, 99);
            else { n = _unisa_put(__u_s, __u_max, n, o < 0 ? "-" : "+", 1); if (o < 0) o = 0 - o; n = _unisa_num(__u_s, __u_max, n, o / 3600 * 100 + o / 60 % 60, 4, 48); } }
#else
        else if (c == 90) n = _unisa_put(__u_s, __u_max, n, __u_tm->tm_zone ? __u_tm->tm_zone : "", 99);
        else if (c == 122) { __u_word o; o = __u_tm->tm_gmtoff; n = _unisa_put(__u_s, __u_max, n, o < 0 ? "-" : "+", 1); if (o < 0) o = 0 - o; n = _unisa_num(__u_s, __u_max, n, o / 3600 * 100 + o / 60 % 60, 4, 48); }
#endif
        else if (c == 115) { struct tm __u_c; __u_c = *__u_tm; n = _unisa_num(__u_s, __u_max, n, (__u_word)mktime(&__u_c), 1, 48); }
        else if (c == 68) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%m/%d/%y", __u_tm);
        else if (c == 70) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%Y-%m-%d", __u_tm);
        else if (c == 84 || c == 88) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%H:%M:%S", __u_tm);
        else if (c == 82) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%H:%M", __u_tm);
        else if (c == 114) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%I:%M:%S %p", __u_tm);
        else if (c == 120) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%m/%d/%y", __u_tm);
        else if (c == 99) n = n + strftime(__u_s + (n < __u_max ? n : __u_max), n < __u_max ? __u_max - n : 0, "%a %b %e %H:%M:%S %Y", __u_tm);
        else { if (n + 1 < __u_max) __u_s[n] = 37; n = n + 1; if (n + 1 < __u_max) __u_s[n] = (char)c; n = n + 1; }
    }
    if (n >= __u_max) { if (__u_max) __u_s[0] = 0; return 0; }   /* did not fit: C99 7.23.3.5p8 */
    __u_s[n] = 0;
    return n;
}
#endif
#if defined(RT_UNIT)
char _unisa_asc[32];
#elif defined(RT_EXTERN)
extern char _unisa_asc[32];
#else
static char _unisa_asc[32];
#endif
#if !__UNISA_FTRIM_LIBC || __UN_asctime
static char *asctime(const struct tm *__u_tm) { strftime(_unisa_asc, 32, "%a %b %e %H:%M:%S %Y\n", __u_tm); return _unisa_asc; }
#endif
#if !__UNISA_FTRIM_LIBC || __UN_ctime
static char *ctime(const time_t *__u_t) { return asctime(localtime(__u_t)); }
#endif
#if !__UNISA_FTRIM_LIBC || __UN_difftime
static double difftime(time_t __u_a, time_t __u_b) { return (double)(__u_a - __u_b); }
#endif
/* clock: user + system processor time from getrusage, in microseconds
   (the kernel's call, no host library).  Windows: not yet (0.0.22). */
#if !defined(_WIN32) && !defined(__UNISA_PYFRONT)
#if !__UNISA_FTRIM_LIBC || __UN_clock
static clock_t clock(void) {
    __u_word __u_ru[18]; __u_word __u_r;
#if defined(__APPLE__) && defined(__x86_64__)
    __u_r = __syscall6(0x2000000L + 117, 0, (__u_word)__u_ru, 0, 0, 0);
#elif defined(__APPLE__)
    __u_r = __syscall6(117, 0, (__u_word)__u_ru, 0, 0, 0);
#elif defined(__x86_64__)
    __u_r = __syscall6(98, 0, (__u_word)__u_ru, 0, 0, 0);
#else
    __u_r = __syscall6(165, 0, (__u_word)__u_ru, 0, 0, 0);
#endif
    if (__u_r < 0) return (clock_t)(0 - 1);
    return (clock_t)((__u_ru[0] + __u_ru[2]) * 1000000 + (__u_ru[1] & 0xFFFFFFFFL) + (__u_ru[3] & 0xFFFFFFFFL));
}
#endif
#endif
#endif

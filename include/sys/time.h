/* The Darwin file-time wrapper supports single-source and split-object builds. */
#ifndef _UNISA_SYS_TIME_H
#define _UNISA_SYS_TIME_H
#include <time.h>
struct timeval { long tv_sec; long tv_usec; };
#ifdef __APPLE__
#include <dlfcn.h>
static int utimes(const char *__u_path, const struct timeval *__u_tv) {
    struct __u_darwin_timeval { long tv_sec; int tv_usec; } __u_t[2];
    static __u_word __u_utimes;
    if (__u_tv) {
        for (int __u_i = 0; __u_i < 2; __u_i++) {
            if (__u_tv[__u_i].tv_usec < 0 || __u_tv[__u_i].tv_usec >= 1000000) {
                errno = EINVAL;
                return -1;
            }
            __u_t[__u_i].tv_sec = __u_tv[__u_i].tv_sec;
            __u_t[__u_i].tv_usec = (int)__u_tv[__u_i].tv_usec;
        }
    }
    if (!__u_utimes) __u_utimes = __u_darwin_libsystem_sym("utimes");
    return __u_darwin_libsystem_call2(__u_utimes, (__u_word)__u_path, __u_tv ? (__u_word)__u_t : 0);
}
#elif !defined(_WIN32)
int utimes(const char *__u_path, const struct timeval __u_t[2]);
#endif
#ifndef _WIN32
int gettimeofday(struct timeval *__u_tv, void *__u_tz);
#endif
/* 0.0.34 L2 (SQLite's Apple path): forwarded to the system C library */
#ifdef __APPLE__
int futimes(int __u_fd, const struct timeval __u_tv[2]);
#endif
#endif

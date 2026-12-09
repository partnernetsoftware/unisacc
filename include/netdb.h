/* netdb.h -- 0.0.19 R19-1; 0.0.25 N1 (macOS/Linux) and 0.0.33 W2 (Windows) forward getaddrinfo to the
 * system resolver.  struct addrinfo per OS: macOS and Windows put ai_canonname before ai_addr. */
#ifndef _UNISA_NETDB_H
#define _UNISA_NETDB_H
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#ifdef __APPLE__
struct addrinfo { int ai_flags; int ai_family; int ai_socktype; int ai_protocol; socklen_t ai_addrlen; char *ai_canonname; struct sockaddr *ai_addr; struct addrinfo *ai_next; };
#define EAI_NONAME 8
#define EAI_FAIL 4
#define EAI_FAMILY 5
#define EAI_MEMORY 6
#define EAI_SERVICE 9
#define AI_PASSIVE 1
#define AI_NUMERICHOST 4
#elif defined(_WIN32)
struct addrinfo { int ai_flags; int ai_family; int ai_socktype; int ai_protocol; size_t ai_addrlen; char *ai_canonname; struct sockaddr *ai_addr; struct addrinfo *ai_next; };
#define AI_PASSIVE 1
#define AI_NUMERICHOST 4
#else
struct addrinfo { int ai_flags; int ai_family; int ai_socktype; int ai_protocol; socklen_t ai_addrlen; struct sockaddr *ai_addr; char *ai_canonname; struct addrinfo *ai_next; };
#define EAI_NONAME (-2)
#define EAI_FAIL (-4)
#define EAI_FAMILY (-6)
#define EAI_MEMORY (-10)
#define EAI_SERVICE (-8)
#define AI_PASSIVE 1
#define AI_NUMERICHOST 4
#endif
#ifndef _WIN32
#include <dlfcn.h>
#ifdef __APPLE__
#define __u_posix_netdb_sym __u_darwin_libsystem_sym
#else
static __u_word __u_posix_netdb_sym(const char *__u_name) {
    static void *__u_netdb_lib;
    if (!__u_netdb_lib) {
        /* Linux prefers its process namespace; libc is the fallback. */
        __u_netdb_lib = dlopen((const char *)0, RTLD_NOW);
        if (!__u_netdb_lib) __u_netdb_lib = dlopen("libc.so.6", RTLD_NOW);
    }
    return __u_netdb_lib ? (__u_word)dlsym(__u_netdb_lib, __u_name) : 0;
}
#endif
static __u_word __u_posix_freeaddrinfo;
static int getaddrinfo(const char *__u_node, const char *__u_service, const struct addrinfo *__u_hints, struct addrinfo **__u_res) {
    static __u_word __u_getaddrinfo;
    __u_word __u_args[10] = {0};
    if (!__u_getaddrinfo) __u_getaddrinfo = __u_posix_netdb_sym("getaddrinfo");
    if (!__u_posix_freeaddrinfo) __u_posix_freeaddrinfo = __u_posix_netdb_sym("freeaddrinfo");
    if (!__u_getaddrinfo || !__u_posix_freeaddrinfo) return EAI_FAIL;
    __u_args[0] = (__u_word)__u_node; __u_args[1] = (__u_word)__u_service;
    __u_args[2] = (__u_word)__u_hints; __u_args[3] = (__u_word)__u_res;
    return (int)__hostcall(__u_getaddrinfo, __u_args);
}
static void freeaddrinfo(struct addrinfo *__u_ai) {
    __u_word __u_args[10] = {0};
    if (!__u_posix_freeaddrinfo) __u_posix_freeaddrinfo = __u_posix_netdb_sym("freeaddrinfo");
    if (!__u_posix_freeaddrinfo) __exit(134);
    __u_args[0] = (__u_word)__u_ai;
    (void)__hostcall(__u_posix_freeaddrinfo, __u_args);
}
#else
/* 0.0.33 W2: Windows forwards too -- getaddrinfo/freeaddrinfo are ws2_32.dll exports (the written
 * image resolves ucrtbase/kernel32/ws2_32 through GetProcAddress, src/main.c:309), so names go to the
 * system resolver (DNS, hosts, search suffixes) instead of the bundled hosts-file reader.  ws2_32 needs
 * WSAStartup before its first call; the getaddrinfo macro below does it once (WSAStartup counts, so a
 * program that calls it again stays balanced).  gai_strerrorA is an inline in Microsoft's headers, not an export:
 * it stays a body here.  Windows struct addrinfo: size_t ai_addrlen, ai_canonname before ai_addr. */
#undef EAI_NONAME
#undef EAI_FAMILY
#undef EAI_MEMORY
#undef EAI_SERVICE
#define EAI_NONAME 11001
#define EAI_FAMILY 10047
#define EAI_MEMORY 8
#define EAI_SERVICE 10109
int getaddrinfo(const char *__u_node, const char *__u_service, const struct addrinfo *__u_hints, struct addrinfo **__u_res);
void freeaddrinfo(struct addrinfo *__u_ai);
int WSAStartup(unsigned short __u_version, void *__u_data);
/* the first call starts Winsock: a function-like macro (not a constructor -- the winsuite runners
 * returned WSANOTINITIALISED 10093 with one) wraps each call; the inner name is the forwarded
 * prototype, since a macro does not expand inside itself, and &getaddrinfo still names it */
#if !__UNISA_FTRIM_LIBC || __UN__unisa_wsa_init
static int _unisa_wsa_init(void) {
    static int __u_done;
    static long long __u_wsadata[64];        /* WSADATA is 408 bytes on Win64; 64 8-byte slots (long is 4 bytes there) */
    if (!__u_done) { __u_done = 1; WSAStartup(0x0202, __u_wsadata); }
    return 0;
}
#endif
#define getaddrinfo(__u_n, __u_s, __u_h, __u_r) (_unisa_wsa_init() + getaddrinfo(__u_n, __u_s, __u_h, __u_r))
#endif
#if !defined(_WIN32) || !__UNISA_FTRIM_LIBC || __UN_gai_strerror
static const char *gai_strerror(int __u_e) {
#ifndef _WIN32
    static __u_word __u_gai_strerror;
    __u_word __u_args[10] = {0};
    if (!__u_gai_strerror) __u_gai_strerror = __u_posix_netdb_sym("gai_strerror");
    if (!__u_gai_strerror) return "gai_strerror unavailable";
    __u_args[0] = (__u_word)__u_e;
    return (const char *)__hostcall(__u_gai_strerror, __u_args);
#else
    return __u_e == EAI_NONAME ? "No such host is known" : __u_e == EAI_SERVICE ? "The specified class was not found"
         : __u_e == EAI_FAMILY ? "Address family not supported" : __u_e == EAI_MEMORY ? "Not enough memory" : "getaddrinfo failed";
#endif
}
#endif
#endif

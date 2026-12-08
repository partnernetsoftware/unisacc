/* dlfcn.h -- 0.0.27 H1.  On Linux and macOS these are prototypes with no body: both routes forward
 * them to the system C library (src/fwdstub.c), so a program loads and looks up real shared
 * libraries.  Loading a library with RTLD_GLOBAL also makes its functions reachable by the
 * forwarder by name (examples/https/post.c).  Windows has no dlfcn; LoadLibrary/GetProcAddress
 * are the native route there. */
#ifndef _UNISA_DLFCN_H
#define _UNISA_DLFCN_H
#ifndef _WIN32
#ifdef __APPLE__
#define RTLD_LAZY   0x1
#define RTLD_NOW    0x2
#define RTLD_LOCAL  0x4
#define RTLD_GLOBAL 0x8
#define RTLD_DEFAULT ((void *)(0 - 2))
#else
#define RTLD_LAZY   0x1
#define RTLD_NOW    0x2
#define RTLD_LOCAL  0x0
#define RTLD_GLOBAL 0x100
#define RTLD_DEFAULT ((void *)0)
#endif
#include <sys/_word.h>
static void *dlopen(const char *__u_path, int __u_mode) {
    __u_word __u_args[10] = {0};
    __u_args[0] = (__u_word)__u_path; __u_args[1] = (__u_word)__u_mode;
    return (void *)__hostcall(__hostaddr0(), __u_args);
}
static void *dlsym(void *__u_handle, const char *__u_name) {
    __u_word __u_args[10] = {0};
    __u_args[0] = (__u_word)__u_handle; __u_args[1] = (__u_word)__u_name;
    return (void *)__hostcall(__hostaddr1(), __u_args);
}
static int dlclose(void *__u_handle) {
    __u_word __u_args[10] = {0};
    __u_args[0] = (__u_word)__u_handle;
    return (int)__hostcall(__hostaddr2(), __u_args);
}
static char *dlerror(void) {
    __u_word __u_args[10] = {0};
    return (char *)__hostcall(__hostaddr3(), __u_args);
}
#endif
#endif

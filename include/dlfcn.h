/* Darwin split objects use the loader's native hostcall slots.
 * Linux retains the whole-source extern path; Windows uses its own API. */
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
#ifdef __APPLE__
#include <errno.h>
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
static __u_word __u_darwin_libsystem_sym(const char *__u_name) {
    static void *__u_libsystem;
    if (!__u_libsystem) __u_libsystem = dlopen("/usr/lib/libSystem.B.dylib", RTLD_NOW);
    return __u_libsystem ? (__u_word)dlsym(__u_libsystem, __u_name) : 0;
}
static int __u_darwin_libsystem_call2(__u_word __u_fn, __u_word __u_a, __u_word __u_b) {
    static __u_word __u_error;
    __u_word __u_args[10] = {0};
    if (!__u_error) __u_error = __u_darwin_libsystem_sym("__error");
    if (!__u_fn || !__u_error) { errno = ENOSYS; return -1; }
    __u_args[0] = __u_a;
    __u_args[1] = __u_b;
    int __u_rc = (int)__hostcall(__u_fn, __u_args);
    if (__u_rc != -1) return __u_rc;
    __u_args[0] = __u_args[1] = 0;
    int *__u_host_errno = (int *)__hostcall(__u_error, __u_args);
    errno = __u_host_errno ? *__u_host_errno : ENOSYS;
    return -1;
}
#else
void *dlopen(const char *__u_path, int __u_mode);
void *dlsym(void *__u_handle, const char *__u_name);
int dlclose(void *__u_handle);
char *dlerror(void);
#endif
#endif
#endif

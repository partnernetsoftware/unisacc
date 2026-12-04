#ifndef _UNISA_SYS_ENVIRON_H
#define _UNISA_SYS_ENVIRON_H
/* 0.0.31 H1'': the process environment, one `char **` for the whole program: external linkage,
   a tentative definition in every unit, merged at link (C99 6.9.2).  <unistd.h> names it `environ`.
   A constructor fills it before main from the block the kernel left after argv (0.0.28 F1);
   -ftrim-libc keeps it as a root (seed/unisa_libneed.c ROOTS_LIST).
   Single carried-body definition shared by <stdio.h> and <stdlib.h>. */
#if defined(RT_EXTERN)
extern char **environ;
#else
char **environ;
#endif
#ifndef _unisa_env
#define _unisa_env environ
#endif
static char *_unisa_envv[4096];
#if !__UNISA_FTRIM_LIBC || __UN__unisa_environ_init
#if defined(RT_FN) && defined(RT_EXTERN)
extern void _unisa_environ_init(void);   /* RT-FN: the RT_UNIT unit's constructor fills environ once */
#else
__attribute__((constructor)) __UNISA_LIBC_LINKAGE void _unisa_environ_init(void) {
    int __u_k; int __u_n;
    if (_unisa_env) return;                 /* another unit's constructor already filled it */
#if defined(_WIN32) && !defined(_UNISA_NO_HOSTCALL)
    /* Windows leaves no block after argv: the environment is kernel32's
       GetEnvironmentStringsA, "NAME=value\0...\0\0".  The block is never freed: environ points
       into it for the life of the process, as the kernel's block does on POSIX.  Entries that
       start with '=' (cmd.exe's per-drive "=C:=C:\..." entries) are not variables and are skipped. */
    {   static __u_word __u_ges; char *__u_p;
        __u_k = 0; __u_n = 0;
        if (!__u_ges) __u_ges = _ux_sym("GetEnvironmentStringsA");
        __u_p = __u_ges ? (char *)_ux_call(__u_ges, 0, 0, 0, 0) : 0;
        while (__u_p && *__u_p && __u_n < 4095) {
            if (*__u_p != 61) { _unisa_envv[__u_n] = __u_p; __u_n = __u_n + 1; }
            while (*__u_p) __u_p = __u_p + 1;
            __u_p = __u_p + 1;
        }
    }
#else
    __u_k = __argc() + 1; __u_n = 0;
    while (__u_n < 4095 && __argv(__u_k) != 0) { _unisa_envv[__u_n] = __argv(__u_k); __u_n = __u_n + 1; __u_k = __u_k + 1; }
#endif
    _unisa_envv[__u_n] = 0;
    _unisa_env = _unisa_envv;
}
#endif
#endif
#endif

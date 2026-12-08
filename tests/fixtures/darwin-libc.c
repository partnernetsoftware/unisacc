#include <dlfcn.h>
#include <errno.h>
#include <netdb.h>
#include <sys/mount.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>

int main(int argc, char **argv) {
    struct timeval times[2] = {{1700000000, 200000}, {1700000001, 300000}};
    struct stat st;
    if (argc != 3) return 1;
    if (utimes(argv[1], times) != 0 || stat(argv[1], &st) != 0) return 2;
    if (st.st_atime != times[0].tv_sec || st.st_mtime != times[1].tv_sec ||
        st.st_atimespec.tv_nsec != 200000000 || st.st_mtimespec.tv_nsec != 300000000) return 3;
    if (utimes(argv[2], times) != -1 || errno != ENOENT) return 4;
    times[1].tv_usec = 1000000;
    if (utimes(argv[1], times) != -1 || errno != EINVAL) return 5;
    if (utimes(argv[1], 0) != 0 || stat(argv[1], &st) != 0 || st.st_mtime == 1700000001) return 6;
    void *system = dlopen("/usr/lib/libSystem.B.dylib", RTLD_NOW);
    if (!system || !dlsym(system, "utimes")) return 7;
    (void)dlerror();
    if (dlsym(system, "__unisacc_missing_symbol") || !dlerror() || dlerror() || dlclose(system)) return 12;
    struct addrinfo hints = {0};
    struct addrinfo *ai = 0;
    hints.ai_flags = AI_NUMERICHOST;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo("127.0.0.1", "80", &hints, &ai) || !ai) return 8;
    if (ai->ai_family != AF_INET || !ai->ai_addr) return 9;
    freeaddrinfo(ai);
    ai = 0;
    int failure = getaddrinfo("not-a-number.invalid", "80", &hints, &ai);
    if (failure != EAI_NONAME || ai) return 10;
    const char *text = gai_strerror(failure);
    const char *success = gai_strerror(0);
    if (!text || !text[0] || !success || !strcmp(text, success)) return 11;
    struct statfs space;
    if (statfs(argv[1], &space) || !space.f_bsize || !space.f_blocks) return 13;
    if (statfs(argv[2], &space) != -1 || errno != ENOENT) return 14;
    return 0;
}

/* tests/cases/argv_bound/check.c -- red check: startup copies argv into __argvv (4096 slots) unbounded.
 *   sh ./unisacc.com tests/cases/argv_bound/check.c -- PRODUCT SCRATCH_DIR
 * Large argc must either run correctly or be refused by a plain nonzero exit; a signal is a failure. */
#include <stdio.h>
#include <stdlib.h>
#include <cx-nested.h>
int main(int argc, char **argv) {
    static char *a[10020];
    static char num[10020][8];
    char src[512];
    FILE *f;
    int sizes[3] = {4000, 9998, 20};
    int i, k, rc, bad = 0;
    if (argc < 3) return 2;
    snprintf(src, sizeof src, "%s/argv_bound_probe.cx", argv[2]);
    f = fopen(src, "w");
    if (!f) return 2;
    fputs("#include <stdio.h>\nint main(int c,char**v){printf(\"%d\",c);return v[c]!=0;}\n", f);
    if (fclose(f)) return 2;
    for (k = 0; k < 3; k++) {
        char *out = 0;
        size_t n = 0;
        a[0] = "sh"; a[1] = argv[1]; a[2] = src; a[3] = "--";
        for (i = 0; i < sizes[k]; i++) { snprintf(num[i], 8, "%d", i); a[4 + i] = num[i]; }
        a[4 + sizes[k]] = 0;
        rc = cx_runv_timeout(a, 60, &out, &n);
        printf("args=%d rc=%d out=%.20s\n", sizes[k], rc, out ? out : "");
        if (rc == 0) { if (!out || atoi(out) != sizes[k] + 1) bad = 1; }
        else if (sizes[k] <= 4000 || rc < 1 || rc >= 124) bad = 1;
        free(out);
    }
    puts(bad ? "ARGV_BOUND_FAIL" : "ARGV_BOUND");
    return bad;
}

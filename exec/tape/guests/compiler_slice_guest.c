/* exec/tape/guests/compiler_slice_guest.c -- Unified compiler tapeslice guest.
 * ABI tag in DATA: "CSLC1".
 * Mode 4 binary argv[1]: unsigned long long bin_blk[2] = { buf_ptr, buf_len }.
 *
 * Contiguous in/out buffer layout:
 *   [0..127] long long hdr[16]
 *     hdr[0] = module_id (1 = cxmod)
 *     hdr[1] = op (cxmod: 1=interface, 2=plan, 3=memo_get)
 *     hdr[2] = flags (bit0=funit, bit1=memo_arm)
 *     hdr[3] = in_off  (8-byte aligned input payload offset)
 *     hdr[4] = in_len  (input payload byte length)
 *     hdr[5] = out_off (8-byte aligned output payload offset)
 *     hdr[6] = out_cap (output payload capacity)
 *     hdr[7] = ret_val (module return code)
 *     hdr[8] = out_len (bytes written to out_off)
 *     hdr[9] = need_out (required out_cap when returning CSLC_NEED_MORE)
 */

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Tape VM builtin hostcalls (slots 11..15, overridden by tapepack) */
#define TAPE_GUEST_MEM_BUILTINS 1
long __tape_mem_copy(void *dst, const void *src, long n) { (void)dst; (void)src; (void)n; return 0L; }
long __tape_mem_cmp(const void *a, const void *b, long n) { (void)a; (void)b; (void)n; return 0L; }
long __tape_mem_chr(const void *buf, long byte_val, long n) { (void)buf; (void)byte_val; (void)n; return -1L; }
long __tape_mem_set(void *dst, long byte_val, long n) { (void)dst; (void)byte_val; (void)n; return 0L; }
long __tape_sha256(const void *p, long n, char *hex) { (void)p; (void)n; (void)hex; return -1L; }

static void tg_cp(void *dst, const void *src, long n) {
    if (n > 0L) (void)__tape_mem_copy(dst, src, n);
}

static long tg_eq(const void *a, const void *b, long n) {
    if (n <= 0L) return 0L;
    return __tape_mem_cmp(a, b, n);
}

static long tg_ch(const void *buf, long c, long n) {
    if (n <= 0L) return -1L;
    return __tape_mem_chr(buf, c & 0xFFL, n);
}

static void tg_st(void *dst, long c, long n) {
    if (n > 0L) (void)__tape_mem_set(dst, c & 0xFFL, n);
}

#include "../../../cx/compiler/cxmod.cx"

enum {
    CSLC_HDR_SIZE = 128,
    CSLC_MOD_CXMOD = 1,
    CSLC_OP_IFACE = 1,
    CSLC_OP_PLAN = 2,
    CSLC_OP_MEMO_GET = 3,
    CSLC_BAD_REQUEST = 16,
    CSLC_NEED_MORE = 17,
    CSLC_FLAG_CONTINUE = 1,
    CSLC_SAY_CAP = 262144,
    CSLC_MEMO_CAP = 32768
};

static const char g_cslc_abi_tag[] = "CSLC1";

/* Captured cxm_say records: sequence of [u32 fd][u32 len][bytes] */
static unsigned char g_say_buf[CSLC_SAY_CAP];
static unsigned int g_say_len;
static char g_memo_buf[CSLC_MEMO_CAP];

static void cslc_wr_u32(unsigned char *p, unsigned int v) {
    p[0] = (unsigned char)(v & 0xffU);
    p[1] = (unsigned char)((v >> 8) & 0xffU);
    p[2] = (unsigned char)((v >> 16) & 0xffU);
    p[3] = (unsigned char)((v >> 24) & 0xffU);
}

static unsigned int cslc_rd_u32(const unsigned char *p) {
    return ((unsigned int)p[0])
         | (((unsigned int)p[1]) << 8)
         | (((unsigned int)p[2]) << 16)
         | (((unsigned int)p[3]) << 24);
}

static int cslc_slen(const char *s) {
    int n = 0;
    if (!s) return 0;
    while (s[n]) n++;
    return n;
}

/* ---- Built-in SHA-256 via Tape VM hostcall slot 15 ---- */
static void cslc_sha(char *p, int n, char *hex) {
    if (n < 0) n = 0;
    (void)__tape_sha256(p, (long)n, hex);
}

/* ---- L0 Hostcall-backed cxmod callbacks ---- */
static int cslc_rd(char *path, char *buf, int cap) {
    int fd;
    int tot = 0;
    long r;
    if (!path || !buf || cap < 0) return -3;
    errno = 0;
    fd = open(path, O_RDONLY, 0);
    if (fd < 0) return (errno == ENOENT) ? -1 : -3;
    while (tot < cap) {
        r = read(fd, buf + tot, (unsigned long)(cap - tot));
        if (r < 0) { (void)close(fd); return -3; }
        if (r == 0) break;
        tot += (int)r;
    }
    if (tot == cap) {
        char extra;
        r = read(fd, &extra, 1);
        if (r > 0) { (void)close(fd); return -2; }
        if (r < 0) { (void)close(fd); return -3; }
    }
    if (close(fd) != 0) return -3;
    return tot;
}

static int cslc_real(const char *path, char *out, int cap) {
    struct stat st;
    static const char hex[] = "0123456789abcdef";
    unsigned long long dev, ino;
    int i, p = 0;
    if (!path || !out || cap < 36) return 0;
    if (stat(path, &st) != 0) return 0;
    dev = (unsigned long long)st.st_dev;
    ino = (unsigned long long)st.st_ino;
    if (dev == 0ULL && ino == 0ULL) return 0;
    out[p++] = 'I';
    out[p++] = ':';
    for (i = 60; i >= 0; i -= 4) out[p++] = hex[(dev >> i) & 0xFULL];
    out[p++] = ':';
    for (i = 60; i >= 0; i -= 4) out[p++] = hex[(ino >> i) & 0xFULL];
    out[p] = 0;
    return p;
}

static int cslc_wr(char *path, char *buf, int n) {
    int fd;
    int off = 0;
    long w;
    if (!path || (!buf && n > 0) || n < 0) return -1;
    /* Tape hostcall open() uses portable hs_flags: 1=WRONLY | 0x10=CREAT | 0x40=TRUNC */
    fd = open(path, 0x51, 0644);
    if (fd < 0) return -1;
    while (off < n) {
        w = write(fd, buf + off, (unsigned long)(n - off));
        if (w <= 0) { (void)close(fd); return -1; }
        off += (int)w;
    }
    if (close(fd) != 0) return -1;
    return 0;
}

static int cslc_say(int fd, char *s, int n) {
    if (n <= 0 || !s) return 0;
    if (g_say_len + 8U + (unsigned int)n <= (unsigned int)CSLC_SAY_CAP) {
        cslc_wr_u32(g_say_buf + g_say_len, (unsigned int)fd);
        cslc_wr_u32(g_say_buf + g_say_len + 4U, (unsigned int)n);
        tg_cp(g_say_buf + g_say_len + 8U, s, (long)n);
        g_say_len += 8U + (unsigned int)n;
    }
    return 0;
}

/* ---- Output writer with overflow measurement ---- */
typedef struct {
    unsigned char *dst;
    unsigned long long cap;
    unsigned long long len;
    int overflow;
} CslcOut;

static void cslc_out_u32(CslcOut *o, unsigned int v) {
    if (o->len + 4ULL <= o->cap) {
        cslc_wr_u32(o->dst + o->len, v);
    } else {
        o->overflow = 1;
    }
    o->len += 4ULL;
}

static void cslc_out_bytes(CslcOut *o, const unsigned char *p, unsigned int n) {
    if (o->len + (unsigned long long)n <= o->cap) {
        tg_cp(o->dst + o->len, p, (long)n);
    } else {
        o->overflow = 1;
    }
    o->len += (unsigned long long)n;
}

static void cslc_out_str(CslcOut *o, const char *s) {
    unsigned int n = (unsigned int)cslc_slen(s);
    cslc_out_u32(o, n);
    if (n > 0U) cslc_out_bytes(o, (const unsigned char *)s, n);
}

/* ---- Input cursor ---- */
typedef struct {
    const unsigned char *src;
    unsigned long long len;
    unsigned long long off;
} CslcIn;

static int cslc_in_u32(CslcIn *in, unsigned int *out) {
    if (in->off + 4ULL > in->len) return 0;
    *out = cslc_rd_u32(in->src + in->off);
    in->off += 4ULL;
    return 1;
}

static int cslc_in_cstr(CslcIn *in, char *dst, int cap) {
    unsigned int n;
    if (!cslc_in_u32(in, &n)) return 0;
    if (in->off + (unsigned long long)n > in->len) return 0;
    if ((int)n >= cap) return 0;
    tg_cp(dst, in->src + in->off, (long)n);
    dst[n] = 0;
    in->off += (unsigned long long)n;
    return 1;
}

static char g_tmpdir[512];
static char g_paths_buf[256][512];
static char *g_paths_ptr[256];

static void cslc_emit_plan_state(CslcOut *o, int n_in_paths, int funit, int memo_arm) {
    int n_all, u, k, ninc, mlen;
    cslc_out_u32(o, (unsigned int)cxm_on_now());
    /* Count total units by querying cxm_count with funit=0 */
    cxm_set_funit(0);
    n_all = cxm_count();
    cxm_set_funit(funit);
    cslc_out_u32(o, (unsigned int)n_all);
    cslc_out_u32(o, (unsigned int)(funit ? cxm_count() : n_all));

    for (u = 0; u < n_all; u++) {
        const char *up = cxm_unit_path(u);
        const char *ap = (u < n_in_paths) ? g_paths_buf[u] : up;
        cslc_out_str(o, up ? up : "");
        cslc_out_str(o, ap ? ap : "");
        ninc = cxm_include_count(u);
        if (ninc < 0) ninc = 0;
        cslc_out_u32(o, (unsigned int)ninc);
        for (k = 0; k < ninc; k++) {
            const char *ip = cxm_incpath(u, k);
            cslc_out_str(o, ip ? ip : "");
        }
    }

    mlen = 0;
    if (memo_arm) {
        mlen = cxm_memo_put(g_memo_buf, CSLC_MEMO_CAP);
        if (mlen < 0) mlen = 0;
    }
    cslc_out_u32(o, (unsigned int)mlen);
    if (mlen > 0) cslc_out_bytes(o, (const unsigned char *)g_memo_buf, (unsigned int)mlen);
}

static int cslc_handle_cxmod(long long *hdr, unsigned char *buf, unsigned long long blen) {
    long long op = hdr[1];
    long long flags = hdr[2];
    unsigned long long in_off = (unsigned long long)hdr[3];
    unsigned long long in_len = (unsigned long long)hdr[4];
    unsigned long long out_off = (unsigned long long)hdr[5];
    unsigned long long out_cap = (unsigned long long)hdr[6];
    int funit = (int)(flags & 1LL);
    int memo_arm = (int)((flags >> 1) & 1LL);
    CslcIn in;
    CslcOut out;
    int rc = 1;
    int n_in_paths = 0;

    if (in_off < (unsigned long long)CSLC_HDR_SIZE || in_off > blen || in_len > blen - in_off) {
        return CSLC_BAD_REQUEST;
    }
    if (out_off < (unsigned long long)CSLC_HDR_SIZE || out_off > blen || out_cap > blen - out_off) {
        return CSLC_BAD_REQUEST;
    }

    in.src = buf + in_off;
    in.len = in_len;
    in.off = 0ULL;
    out.dst = buf + out_off;
    out.cap = out_cap;
    out.len = 0ULL;
    out.overflow = 0;

    g_say_len = 0U;

    if (!cslc_in_cstr(&in, g_tmpdir, sizeof g_tmpdir)) return CSLC_BAD_REQUEST;
    if (cxm_bind(cslc_rd, cslc_wr, cslc_say, cslc_sha, g_tmpdir) != 0) {
        hdr[7] = 1LL;
        hdr[8] = 0LL;
        return 0;
    }
    cxm_bind_real(cslc_real);
    cxm_set_on(0);
    cxm_set_funit(funit);

    if (op == (long long)CSLC_OP_IFACE) {
        if (!cslc_in_cstr(&in, g_paths_buf[0], 512)) return CSLC_BAD_REQUEST;
        rc = cxm_interface(g_paths_buf[0]);
        cslc_out_u32(&out, g_say_len);
        if (g_say_len > 0U) cslc_out_bytes(&out, g_say_buf, g_say_len);
    } else if (op == (long long)CSLC_OP_PLAN) {
        unsigned int np = 0U, i;
        unsigned long long scr_off = (unsigned long long)hdr[10];
        unsigned long long scr_cap = (unsigned long long)hdr[11];
        int is_resume = (hdr[12] != 0LL) ? 1 : 0;
        int has_scr = (scr_off >= (unsigned long long)CSLC_HDR_SIZE && scr_off <= blen &&
                       scr_cap >= 1024ULL && scr_cap <= blen - scr_off) ? 1 : 0;
        if (!cslc_in_u32(&in, &np) || np == 0U || np > 256U) return CSLC_BAD_REQUEST;
        for (i = 0U; i < np; i++) {
            if (!cslc_in_cstr(&in, g_paths_buf[i], 512)) return CSLC_BAD_REQUEST;
            g_paths_ptr[i] = g_paths_buf[i];
        }
        n_in_paths = (int)np;
        if (memo_arm) cxm_memo_arm();
        if (has_scr) {
            cxm_set_chunk(1);
            if (is_resume) {
                unsigned char *sp = buf + scr_off;
                unsigned int sl = cslc_rd_u32(sp);
                unsigned long long soff = 4ULL + (unsigned long long)sl;
                if (sl > (unsigned int)CSLC_SAY_CAP || soff > scr_cap) return CSLC_BAD_REQUEST;
                if (sl > 0U) tg_cp(g_say_buf, sp + 4, (long)sl);
                g_say_len = sl;
                if (cxm_state_load(sp + soff, (long)(scr_cap - soff)) != 0) return CSLC_BAD_REQUEST;
            }
        } else {
            cxm_set_chunk(0);
        }
        rc = cxm_plan(g_paths_ptr, n_in_paths);
        if (rc == 97 && has_scr) {
            unsigned char *sp = buf + scr_off;
            unsigned long long soff = 4ULL + (unsigned long long)g_say_len;
            if (soff > scr_cap) return CSLC_BAD_REQUEST;
            cslc_wr_u32(sp, g_say_len);
            if (g_say_len > 0U) tg_cp(sp + 4, g_say_buf, (long)g_say_len);
            if (cxm_state_save(sp + soff, (long)(scr_cap - soff)) < 0L) return CSLC_BAD_REQUEST;
            hdr[7] = 0LL;
            hdr[8] = 0LL;
            hdr[9] = 0LL;
            hdr[12] = 1LL;
            hdr[15] = (long long)CSLC_FLAG_CONTINUE;
            return CSLC_NEED_MORE;
        }
        hdr[12] = 0LL;
        hdr[15] = 0LL;
        cslc_out_u32(&out, g_say_len);
        if (g_say_len > 0U) cslc_out_bytes(&out, g_say_buf, g_say_len);
        if (rc == 0) {
            cslc_emit_plan_state(&out, n_in_paths, funit, memo_arm);
        }
    } else if (op == (long long)CSLC_OP_MEMO_GET) {
        unsigned int bl = 0U;
        if (!cslc_in_u32(&in, &bl) || in.off + (unsigned long long)bl > in.len) {
            return CSLC_BAD_REQUEST;
        }
        rc = cxm_memo_get((char *)(in.src + in.off), (int)bl);
        cslc_out_u32(&out, g_say_len);
        if (g_say_len > 0U) cslc_out_bytes(&out, g_say_buf, g_say_len);
        if (rc == 0) {
            cslc_emit_plan_state(&out, 0, funit, 0);
        }
    } else {
        return CSLC_BAD_REQUEST;
    }

    hdr[7] = (long long)rc;
    if (out.overflow) {
        hdr[8] = 0LL;
        hdr[9] = (long long)out.len;
        return CSLC_NEED_MORE;
    }
    hdr[8] = (long long)out.len;
    hdr[9] = 0LL;
    return 0;
}

int main(int argc, char **argv) {
    unsigned long long *blk;
    unsigned char *buf;
    unsigned long long blen;
    long long *hdr;

    if (argc < 2 || !argv[1]) return CSLC_BAD_REQUEST;
    blk = (unsigned long long *)argv[1];
    buf = (unsigned char *)blk[0];
    blen = blk[1];
    if (!buf || blen < (unsigned long long)CSLC_HDR_SIZE) return CSLC_BAD_REQUEST;
    { const char *abi = "CSLC1"; if (abi[0] != 'C') return CSLC_BAD_REQUEST; }
    cxm_fn_cp = __tape_mem_copy;
    cxm_fn_eq = __tape_mem_cmp;
    cxm_fn_ch = __tape_mem_chr;
    cxm_fn_st = __tape_mem_set;

    hdr = (long long *)buf;
    if (hdr[0] == (long long)CSLC_MOD_CXMOD) {
        return cslc_handle_cxmod(hdr, buf, blen);
    }
    return CSLC_BAD_REQUEST;
}

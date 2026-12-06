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

/* Tape VM bulk-memory builtin hostcalls (slots 11..14, overridden by tapepack) */
#define TAPE_GUEST_MEM_BUILTINS 1
long __tape_mem_copy(void *dst, const void *src, long n) { (void)dst; (void)src; (void)n; return 0L; }
long __tape_mem_cmp(const void *a, const void *b, long n) { (void)a; (void)b; (void)n; return 0L; }
long __tape_mem_chr(const void *buf, long byte_val, long n) { (void)buf; (void)byte_val; (void)n; return -1L; }
long __tape_mem_set(void *dst, long byte_val, long n) { (void)dst; (void)byte_val; (void)n; return 0L; }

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

/* ---- Built-in SHA-256 (zero external deps) ---- */
static const unsigned int g_sha_k[64] = {
    0x428a2f98U, 0x71374491U, 0xb5c0fbcfU, 0xe9b5dba5U,
    0x3956c25bU, 0x59f111f1U, 0x923f82a4U, 0xab1c5ed5U,
    0xd807aa98U, 0x12835b01U, 0x243185beU, 0x550c7dc3U,
    0x72be5d74U, 0x80deb1feU, 0x9bdc06a7U, 0xc19bf174U,
    0xe49b69c1U, 0xefbe4786U, 0x0fc19dc6U, 0x240ca1ccU,
    0x2de92c6fU, 0x4a7484aaU, 0x5cb0a9dcU, 0x76f988daU,
    0x983e5152U, 0xa831c66dU, 0xb00327c8U, 0xbf597fc7U,
    0xc6e00bf3U, 0xd5a79147U, 0x06ca6351U, 0x14292967U,
    0x27b70a85U, 0x2e1b2138U, 0x4d2c6dfcU, 0x53380d13U,
    0x650a7354U, 0x766a0abbU, 0x81c2c92eU, 0x92722c85U,
    0xa2bfe8a1U, 0xa81a664bU, 0xc24b8b70U, 0xc76c51a3U,
    0xd192e819U, 0xd6990624U, 0xf40e3585U, 0x106aa070U,
    0x19a4c116U, 0x1e376c08U, 0x2748774cU, 0x34b0bcb5U,
    0x391c0cb3U, 0x4ed8aa4aU, 0x5b9cca4fU, 0x682e6ff3U,
    0x748f82eeU, 0x78a5636fU, 0x84c87814U, 0x8cc70208U,
    0x90befffaU, 0xa4506cebU, 0xbef9a3f7U, 0xc67178f2U
};

static unsigned int cslc_rotr(unsigned int x, unsigned int n) {
    return (x >> n) | (x << (32U - n));
}

static void cslc_sha_block(unsigned int h[8], const unsigned char blk[64]) {
    unsigned int w[64];
    unsigned int a, b, c, d, e, f, g, hh, s0, s1, ch, maj, t1, t2;
    int i;
    for (i = 0; i < 16; i++) {
        w[i] = ((unsigned int)blk[i * 4] << 24)
             | ((unsigned int)blk[i * 4 + 1] << 16)
             | ((unsigned int)blk[i * 4 + 2] << 8)
             | ((unsigned int)blk[i * 4 + 3]);
    }
    for (i = 16; i < 64; i++) {
        s0 = cslc_rotr(w[i - 15], 7U) ^ cslc_rotr(w[i - 15], 18U) ^ (w[i - 15] >> 3);
        s1 = cslc_rotr(w[i - 2], 17U) ^ cslc_rotr(w[i - 2], 19U) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = h[0]; b = h[1]; c = h[2]; d = h[3];
    e = h[4]; f = h[5]; g = h[6]; hh = h[7];
    for (i = 0; i < 64; i++) {
        s1 = cslc_rotr(e, 6U) ^ cslc_rotr(e, 11U) ^ cslc_rotr(e, 25U);
        ch = (e & f) ^ ((~e) & g);
        t1 = hh + s1 + ch + g_sha_k[i] + w[i];
        s0 = cslc_rotr(a, 2U) ^ cslc_rotr(a, 13U) ^ cslc_rotr(a, 22U);
        maj = (a & b) ^ (a & c) ^ (b & c);
        t2 = s0 + maj;
        hh = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d;
    h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
}

static void cslc_sha(char *p, int n, char *hex) {
    static const char hx[] = "0123456789abcdef";
    unsigned int h[8];
    unsigned char blk[64];
    unsigned long long bits;
    int off = 0;
    int i, rem;

    h[0] = 0x6a09e667U; h[1] = 0xbb67ae85U; h[2] = 0x3c6ef372U; h[3] = 0xa54ff53aU;
    h[4] = 0x510e527fU; h[5] = 0x9b05688cU; h[6] = 0x1f83d9abU; h[7] = 0x5be0cd19U;
    if (n < 0) n = 0;
    bits = ((unsigned long long)(unsigned int)n) * 8ULL;

    while (n - off >= 64) {
        cslc_sha_block(h, (const unsigned char *)(p + off));
        off += 64;
    }
    rem = n - off;
    for (i = 0; i < rem; i++) blk[i] = (unsigned char)p[off + i];
    blk[rem++] = 0x80U;
    if (rem > 56) {
        while (rem < 64) blk[rem++] = 0;
        cslc_sha_block(h, blk);
        rem = 0;
    }
    while (rem < 56) blk[rem++] = 0;
    for (i = 0; i < 8; i++) {
        blk[56 + i] = (unsigned char)((bits >> (56 - i * 8)) & 0xffULL);
    }
    cslc_sha_block(h, blk);
    for (i = 0; i < 8; i++) {
        hex[i * 8 + 0] = hx[(h[i] >> 28) & 15U];
        hex[i * 8 + 1] = hx[(h[i] >> 24) & 15U];
        hex[i * 8 + 2] = hx[(h[i] >> 20) & 15U];
        hex[i * 8 + 3] = hx[(h[i] >> 16) & 15U];
        hex[i * 8 + 4] = hx[(h[i] >> 12) & 15U];
        hex[i * 8 + 5] = hx[(h[i] >> 8) & 15U];
        hex[i * 8 + 6] = hx[(h[i] >> 4) & 15U];
        hex[i * 8 + 7] = hx[h[i] & 15U];
    }
    hex[64] = 0;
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
    cxm_bind_real(0);
    cxm_set_on(0);
    cxm_set_funit(funit);

    if (op == (long long)CSLC_OP_IFACE) {
        if (!cslc_in_cstr(&in, g_paths_buf[0], 512)) return CSLC_BAD_REQUEST;
        rc = cxm_interface(g_paths_buf[0]);
        cslc_out_u32(&out, g_say_len);
        if (g_say_len > 0U) cslc_out_bytes(&out, g_say_buf, g_say_len);
    } else if (op == (long long)CSLC_OP_PLAN) {
        unsigned int np = 0U, i;
        if (!cslc_in_u32(&in, &np) || np == 0U || np > 256U) return CSLC_BAD_REQUEST;
        for (i = 0U; i < np; i++) {
            if (!cslc_in_cstr(&in, g_paths_buf[i], 512)) return CSLC_BAD_REQUEST;
            g_paths_ptr[i] = g_paths_buf[i];
        }
        n_in_paths = (int)np;
        if (memo_arm) cxm_memo_arm();
        rc = cxm_plan(g_paths_ptr, n_in_paths);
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

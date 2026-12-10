/* ---- .cx modules, slice CX2a (research/cx2-module-design.md 1-4), shared by both drivers like src/fwdstub.c ----
   A .cx unit names the modules it uses with `#pragma unisa use NAME` (NAME = seg(.seg)*, seg = [a-z_][a-z0-9_]*,
   resolved beside the using file only, dots are directories; std and std.cx are the built-in prelude, other std.X
   are refused).  The driver takes the breadth-first closure of the command-line sources over `use` (each module once,
   appended after them), refuses cycles and a used module that defines main, and gives every .cx unit its forced
   includes: cx.h, the -include list, then the derived interface (CXIF v0) of each module in its use closure in
   dependency order -- the whole CXIF of a direct use, only the type part of a transitive one.
   CXIF v0 is text: one pass over the module source (splices joined, comments removed, strings respected) that splits
   file-scope items at a depth-0 ';' or at the '}' closing a function body, and exports the prototype of each
   non-static function definition and every typedef / struct-union-enum definition, whitespace collapsed.  When
   cxpack.tsv sits in the module file's directory and a row's path matches that file, only the comma-separated
   public names on that row are exported; a module with no such row still exports every non-static function.
   An exported
   object, a prototype the module does not define, a module macro inside an exported item, an export under #if and a
   reserved name prefix are refused by name.  Collisions (one function exported by two modules, a unit defining a
   name a module exports, one type name from two modules a unit can see) are refused before compilation.
   Each CXIF is written once, content-addressed, to $TMPDIR/ua-cxif-<sha16>.h; its bytes depend on the module
   bytes, this generator, and a matching cxpack.tsv row when one exists.  .c units are never scanned and their include list is exactly the -include list.
   The driver supplies cxm_rd (length, -1 ENOENT only, -2 too large, -3 other read/open/close error), cxm_wr (write a file) and cxm_say
   (bytes to fd 1 or 2).  Inspection: -cx-interface M.cx prints the CXIF, -cx-plan prints the units as TSV:
   index, compile path, forced includes. */
#include "../include/unisa_sha256.h"
int cxm_rd(char *path, char *buf, int cap);
int cxm_wr(char *path, char *buf, int n);
int cxm_say(int fd, char *s, int n);

#define CXM_MAXU 256
#define CXM_MAXUSE 48
#define CXM_MAXDECL 48
#define CXM_MAXEXP 128
#define CXM_PATHW 512
#define CXM_NAMEW 128
#define CXM_SRCMAX 1048576
#define CXM_IFMAX 262144
#define CXM_ITEMS 8192
#define CXM_SYMS 4096
#define CXM_SYMW 64
#define CXM_MACROS 1024

int cxm_wantplan; int cxm_wantif;
char cxm_src[CXM_SRCMAX + 1]; int cxm_nsrc;
#define CXM_CACHE_CAP (4 * 1024 * 1024)
char cxm_cache[CXM_CACHE_CAP];
int cxm_ncache;
int cxm_coff[CXM_MAXU];
int cxm_clen[CXM_MAXU];
char cxm_cmp[CXM_IFMAX + 1];
char cxm_out[CXM_IFMAX + 1]; int cxm_nout;
char cxm_msg[2048]; int cxm_nmsg;
int cxm_n; int cxm_on;
char *cxm_arg[CXM_MAXU];
char cxm_path[CXM_MAXU][CXM_PATHW];
char cxm_canon[CXM_MAXU][CXM_PATHW];
char cxm_name[CXM_MAXU][CXM_NAMEW];
char cxm_stem[CXM_MAXU][CXM_NAMEW];
int cxm_iscx[CXM_MAXU]; int cxm_lib[CXM_MAXU]; char cxm_hasinc_u[CXM_MAXU];
int cxm_use[CXM_MAXU][CXM_MAXDECL]; int cxm_nuse[CXM_MAXU];
/* per use, the imported symbol and its alias (both empty = import the whole module) */
char cxm_usym[CXM_MAXU][CXM_MAXDECL][CXM_SYMW]; char cxm_ualias[CXM_MAXU][CXM_MAXDECL][CXM_SYMW];
int cxm_uline[CXM_MAXU][CXM_MAXDECL];
char cxm_reach[CXM_MAXU][CXM_MAXU];
int cxm_topo[CXM_MAXU]; int cxm_ntopo; int cxm_color[CXM_MAXU]; int cxm_stk[CXM_MAXU]; int cxm_nstk;
char cxm_ift[CXM_IFMAX + 1]; int cxm_nift;
int cxm_tb[CXM_MAXU]; int cxm_te[CXM_MAXU]; int cxm_fb[CXM_MAXU]; int cxm_fe[CXM_MAXU];
char cxm_sha[CXM_MAXU][17];
char cxm_full[CXM_MAXU][CXM_PATHW]; char cxm_typ[CXM_MAXU][CXM_PATHW];
int cxm_inc[CXM_MAXU][CXM_MAXU]; int cxm_ninc[CXM_MAXU];
/* renamed-CXIF path pool; cxm_inc[u][k] < 0 means cxm_renpool[-(x)-1] */
char cxm_renpool[CXM_MAXU * CXM_MAXDECL][CXM_PATHW]; int cxm_nren;
/* body-symbol rename: cxm_bodysrc[v] is a rewritten source of module v ("#define sym alias" head),
   empty = compile the original source.  One rename per module (the common case). */
char cxm_bodysrc[CXM_MAXU][CXM_PATHW];
/* `#pragma unisa export NAME[,NAME...]` of the unit being scanned (reset by every cxm_scan): the public list
   of its own non-static functions.  cxm_modseen: the unit's `#pragma unisa module` line was already read. */
char cxm_exp[CXM_MAXEXP][CXM_SYMW]; int cxm_nexp; int cxm_modseen;
/* `#pragma unisa owns NAME [NAME...]` of the unit being scanned (mode 0, reset by every cxm_scan): functions that
   return an owned block (prd_cx.md 11.7); cxm_ownl is the pragma line.  A unit without owns never reads these. */
char cxm_own[CXM_MAXEXP][CXM_SYMW]; int cxm_ownl[CXM_MAXEXP]; int cxm_nown;
/* `#pragma unisa safe` (cxm_safe: its line) and `#pragma unisa unsafe NAME...` of the scanned unit (plans/v0.0.77.md
   P5); cxf_rel: one-line `#define NAME(x) free(x)` releaser macros seen by the scan (blanked lines keep no text) */
int cxm_safe; char cxm_uns[CXM_MAXEXP][CXM_SYMW]; int cxm_unsl[CXM_MAXEXP]; int cxm_nuns;
#define CXF_R 32
static char cxf_rel[CXF_R][CXM_SYMW]; static int cxf_nrel;
/* exported and defined names: kind 0 a module's function, 1 a module's type name (typedef, "struct T", enum
   constant), 2 a non-static function defined by a unit that is not a module, 3 a module's non-static function
   that is not public (no prototype in the interface; only names the owner of a refused call) */
char cxm_sym[CXM_SYMS][CXM_SYMW]; int cxm_symu[CXM_SYMS]; int cxm_syml[CXM_SYMS]; int cxm_symk[CXM_SYMS];
int cxm_symb[CXM_SYMS]; int cxm_syme[CXM_SYMS]; int cxm_nsym;
int cxm_hd[512]; int cxm_hn[CXM_SYMS]; int cxm_cb[CXM_SYMS];   /* name hash chains over cxm_sym: head and next, both index+1, 0 = end */
/* the file being scanned: its items and macros */
int cxm_ib[CXM_ITEMS]; int cxm_ie[CXM_ITEMS]; int cxm_ibody[CXM_ITEMS]; int cxm_iline[CXM_ITEMS]; int cxm_icond[CXM_ITEMS];
int cxm_inb[CXM_ITEMS]; int cxm_inl[CXM_ITEMS]; int cxm_iisfn[CXM_ITEMS]; static signed char cxm_ihasdn[CXM_ITEMS]; static unsigned char cxm_iflags[CXM_ITEMS];
/* cxroot.tsv cache (reset in cxm_plan_inner) */
int cxm_rc_n;
char cxm_rc_dir[32][CXM_PATHW];
static signed char cxm_rc_hit[32]; /* 0 = no cxroot.tsv, 1 = found */
int cxm_rc_has;
char cxm_rc_file[CXM_PATHW];
char cxm_rc_fdir[CXM_PATHW];
int cxm_rc_fdl;
char cxm_rc_buf[8192];
int cxm_rc_blen;
int cxm_rc_nrows;
int cxm_rc_pb[64]; int cxm_rc_pe[64]; int cxm_rc_db[64]; int cxm_rc_de[64];
int cxm_pack_u;
int cxm_ikind[CXM_ITEMS]; int cxm_nitem;
char cxm_mac[CXM_MACROS][CXM_SYMW]; int cxm_nmac;
int cxm_mhd[256]; int cxm_mhn[CXM_MACROS];
/* -funit: cxm_expand keeps only the command-line units. Their direct `use`
   still yields a CXIF declaration; the used modules' bodies stay out of the
   object, so their functions are undefined references for the link. */
int cxm_funit; int cxm_rootn;
int cxm_strict_r1;
static unsigned char cxm_use_pub[CXM_MAXU][CXM_MAXUSE];
static unsigned long long cxm_fhash[CXM_MAXU];
int cxm_flen[CXM_MAXU];
char cxm_extc[64][CXM_SYMW];
int cxm_extc_u[64];
int cxm_nextc;
static unsigned char cxm_exp_is_pub[CXM_MAXEXP];
char cxm_mprefix[CXM_MAXU][CXM_SYMW];
char cxm_pkg_sym[64][CXM_SYMW];
int cxm_pkg_owner[64];
int cxm_npkgsym;
/* function declarators this unit itself writes (a prototype or a definition). A call is visible when the
   name is here or exported by a module this unit directly uses. */
#define CXM_LOCS 4096
#define CXM_RCN 320
char cxm_rk[CXM_RCN][CXM_PATHW]; char cxm_rv[CXM_RCN][CXM_PATHW]; int cxm_rok[CXM_RCN]; int cxm_rn;   /* canonical-path memo, one plan */
char cxm_locn[CXM_LOCS][CXM_SYMW]; int cxm_locu[CXM_LOCS]; int cxm_nloc;
int cxm_badcalls;
int cxm_tokb; int cxm_tokl;

static long (*cxm_fn_cp)(void *, const void *, long) = 0;
static long (*cxm_fn_eq)(const void *, const void *, long) = 0;
static long (*cxm_fn_ch)(const void *, long, long) = 0;
static long (*cxm_fn_st)(void *, long, long) = 0;

static void cxm_i_cp(void *d, const void *s, long n) {
    if (cxm_fn_cp) { cxm_fn_cp(d, s, n); return; }
    { unsigned char *dp = (unsigned char *)d; const unsigned char *sp = (const unsigned char *)s; long i = 0; while (i < n) { dp[i] = sp[i]; i = i + 1; } }
}
static void cxm_i_st(void *d, long c, long n) {
    if (cxm_fn_st) { cxm_fn_st(d, c, n); return; }
    { unsigned char *dp = (unsigned char *)d; unsigned char v = (unsigned char)(c & 255); long i = 0; while (i < n) { dp[i] = v; i = i + 1; } }
}
static long cxm_i_ch(const void *b, long c, long n) {
    if (cxm_fn_ch) return cxm_fn_ch(b, c, n);
    { const unsigned char *bp = (const unsigned char *)b; unsigned char v = (unsigned char)(c & 255); long i = 0; while (i < n) { if (bp[i] == v) return i; i = i + 1; } return -1; }
}
int cxm_i_len_inner(char *s) {
    if (cxm_fn_ch) { long r = cxm_fn_ch(s, 0, 256); if (r >= 0) return (int)r; }
    { int n = 0; while (s[n]) n = n + 1; return n; }
}
int cxm_i_eq_inner(char *a, char *b) {
    if (cxm_fn_eq) {
        int na, nb;
        if (a[0] != b[0]) return 0;
        na = cxm_i_len_inner(a); nb = cxm_i_len_inner(b);
        if (na != nb) return 0;
        return cxm_fn_eq(a, b, (long)na) == 0;
    }
    { int k = 0; while (a[k] && a[k] == b[k]) k = k + 1; return a[k] == b[k]; }
}
int cxm_i_eqsn_inner(char *a, char *b, int n) {
    if (cxm_fn_eq) {
        if (n < 0) return 0;
        if (cxm_i_len_inner(a) != n) return 0;
        return cxm_fn_eq(a, b, (long)n) == 0;
    }
    { int k = 0; while (a[k]) k++; if (k != n) return 0; for (k = 0; k < n; k++) if (a[k] != b[k]) return 0; return 1; }
}
int cxm_i_eqn_inner(char *a, int n, char *b) {
    if (cxm_fn_eq) {
        if (n < 0) return 0;
        if (n > 0 && a[0] != b[0]) return 0;
        if (cxm_i_len_inner(b) != n) return 0;
        return cxm_fn_eq(a, b, (long)n) == 0;
    }
    { int k = 0; while (k < n && b[k] && a[k] == b[k]) k = k + 1; return k == n && b[k] == 0; }
}
int cxm_i_cpy_inner(char *d, char *s, int cap) {
    if (cxm_fn_cp) {
        int k = cxm_i_len_inner(s);
        if (k > cap - 1) k = cap - 1;
        if (k < 0) k = 0;
        cxm_fn_cp(d, s, (long)k);
        d[k] = 0;
        return k;
    }
    { int k = 0; while (s[k] && k < cap - 1) { d[k] = s[k]; k = k + 1; } d[k] = 0; return k; }
}
int cxm_i_cpyn_inner(char *d, char *s, int n, int cap) {
    if (cxm_fn_cp) {
        int k = n;
        if (k > cap - 1) k = cap - 1;
        if (k < 0) k = 0;
        cxm_fn_cp(d, s, (long)k);
        d[k] = 0;
        return k;
    }
    { int k = 0; while (k < n && k < cap - 1) { d[k] = s[k]; k = k + 1; } d[k] = 0; return k; }
}

int cxm_len(char *s) { return cxm_i_len_inner(s); }
int cxm_eq(char *a, char *b) { return cxm_i_eq_inner(a, b); }
int cxm_eqsn(char *a, char *b, int n) { return cxm_i_eqsn_inner(a, b, n); }
int cxm_eqn(char *a, int n, char *b) { return cxm_i_eqn_inner(a, n, b); }
static unsigned char cxm_cht[256];
int cxm_cht_ready = 0;
static void cxm_cht_init(void) {
    int c;
    if (cxm_cht_ready) return;
    c = 0;
    while (c < 256) {
        unsigned char f = 0;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') f = f | 1;
        if (c <= 32) f = f | 2;
        if (c >= '0' && c <= '9') f = f | 4;
        if (c == '\\' || c == '/' || c == '"' || c == 39) f = f | 8;
        if (c == '(' || c == ')' || c == '{' || c == '}' || c == ';' || c == '=' || c == '"' || c == 39) f = f | 16;
        if (c == '\n' || c == '"' || c == 39 || c == '{' || c == '(' || c == '[' || c == '}' || c == ')' || c == ']') f = f | 32;
        cxm_cht[c] = f;
        c = c + 1;
    }
    cxm_cht_ready = 1;
}
int cxm_idch(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }
int cxm_cpy(char *d, char *s, int cap) { return cxm_i_cpy_inner(d, s, cap); }
int cxm_cpyn(char *d, char *s, int n, int cap) { return cxm_i_cpyn_inner(d, s, n, cap); }
static unsigned char cxm_mac_c0[256];
int cxm_mac_minl;
int cxm_mac_maxl;
static void cxm_macreset(void) {
    cxm_nmac = 0; cxm_mac_minl = 999999; cxm_mac_maxl = 0;
    cxm_i_st(cxm_mhd, 0, (long)sizeof(cxm_mhd));
    cxm_i_st(cxm_mac_c0, 0, (long)sizeof(cxm_mac_c0));
}
static void cxm_addmac(char *s, int wb, int l) {
    int h = 0, k = 0;
    if (l <= 0 || cxm_nmac >= CXM_MACROS) return;
    if (l >= CXM_SYMW) l = CXM_SYMW - 1;
    cxm_mac_c0[(unsigned char)s[wb]] = 1;
    if (l < cxm_mac_minl) cxm_mac_minl = l;
    if (l > cxm_mac_maxl) cxm_mac_maxl = l;
    while (k < l) { h = (h * 31 + (s[wb + k] & 255)) & 65535; k = k + 1; }
    h = h & 255;
    cxm_cpyn(cxm_mac[cxm_nmac], s + wb, l, CXM_SYMW);
    cxm_mhn[cxm_nmac] = cxm_mhd[h]; cxm_mhd[h] = cxm_nmac + 1;
    cxm_nmac = cxm_nmac + 1;
}
/* the message buffer: "cx: ..." lines to stderr */
int cxm_m(char *s) { while (*s && cxm_nmsg < 2000) { cxm_msg[cxm_nmsg] = *s; cxm_nmsg = cxm_nmsg + 1; s = s + 1; } return 0; }
int cxm_mn(char *s, int n) { int k; k = 0; while (k < n && cxm_nmsg < 2000) { cxm_msg[cxm_nmsg] = s[k]; cxm_nmsg = cxm_nmsg + 1; k = k + 1; } return 0; }
int cxm_md(int v) { char d[16]; int n; n = 0; if (v == 0) { d[0] = '0'; n = 1; } while (v > 0) { d[n] = '0' + v % 10; v = v / 10; n = n + 1; } while (n > 0) { n = n - 1; cxm_mn(d + n, 1); } return 0; }
int cxm_start(int u, int line) {         /* "cx: PATH:LINE: " (no location when u < 0) */
    cxm_nmsg = 0; cxm_m("cx: ");
    if (u >= 0) { cxm_m(cxm_arg[u]); cxm_m(":"); cxm_md(line); cxm_m(": "); }
    return 0;
}
int cxm_fail(void) { cxm_m("\n"); cxm_say(2, cxm_msg, cxm_nmsg); return 1; }
/* Bound warning bytes as well as lines so a later error fits in a 4 KiB receipt. */
#define CXM_WARN_MAX 4
#define CXM_WARN_PATH 384
int cxm_warn_last[CXM_MAXU];
int cxm_warn_shown, cxm_warn_hidden;

static void cxm_warn_reset(void) {
    cxm_i_st(cxm_warn_last, 0, (long)sizeof(cxm_warn_last));
    cxm_warn_shown = 0;
    cxm_warn_hidden = 0;
}

static void cxm_warn_old(int u, int line) {
    /* Explicit inputs can name the same normalized file more than once. */
    for (int v = 0; v < u; v++) {
        if (cxm_eq(cxm_path[v], cxm_path[u])) { u = v; break; }
    }
    int last = cxm_warn_last[u];
    if (line <= last) return; /* Later scans revisit the same file from line 1. */
    cxm_warn_last[u] = line;
    if (last || cxm_warn_shown >= CXM_WARN_MAX) {
        cxm_warn_hidden++;
        return;
    }
    cxm_warn_shown++;
    int length = cxm_len(cxm_arg[u]);
    cxm_start(-1, 0);
    cxm_mn(cxm_arg[u], length > CXM_WARN_PATH ? CXM_WARN_PATH : length);
    if (length > CXM_WARN_PATH) cxm_m("...");
    cxm_m(":"); cxm_md(line); cxm_m(": ");
    cxm_m("warning: #pragma unisa is deprecated. Use #pragma cx instead.\n");
    cxm_say(2, cxm_msg, cxm_nmsg);
}

static void cxm_warn_summary(void) {
    if (!cxm_warn_hidden) return;
    cxm_start(-1, 0);
    cxm_m("warning: "); cxm_md(cxm_warn_hidden);
    cxm_m(" more old-spelling pragmas. Use #pragma cx instead.\n");
    cxm_say(2, cxm_msg, cxm_nmsg);
}
/* the out buffer: generated text */
int cxm_o(char *s) {
    int k = cxm_i_len_inner(s);
    int rem = CXM_IFMAX - cxm_nout;
    if (k > rem) k = rem;
    if (k > 0) { cxm_i_cp(cxm_out + cxm_nout, s, (long)k); cxm_nout = cxm_nout + k; }
    return 0;
}
int cxm_on2(char *s, int n) {
    int k = n;
    int rem = CXM_IFMAX - cxm_nout;
    if (k > rem) k = rem;
    if (k > 0) { cxm_i_cp(cxm_out + cxm_nout, s, (long)k); cxm_nout = cxm_nout + k; }
    return 0;
}
/* decimal v into the out buffer (cxm_md writes the message buffer, not generated text) */
int cxm_od(int v) { char d[16]; int n; n = 0; if (v == 0) { d[0] = '0'; n = 1; } while (v > 0) { d[n] = '0' + v % 10; v = v / 10; n = n + 1; } while (n > 0) { n = n - 1; cxm_on2(d + n, 1); } return 0; }
/* like cxm_on2 over s[b..e), but every identifier token equal to SYM is written as
   ALIAS (both NUL-terminated; ALIAS empty means drop the rename).  Whitespace is
   copied as-is, so the rename is token-exact and never touches a longer name. */
int cxm_on_rename(char *s, int b, int e, char *sym, char *alias) {
    int i;
    i = b;
    while (i < e) {
        if (cxm_idch(s[i] & 255)) {
            int j = i; while (j < e && cxm_idch(s[j] & 255)) j = j + 1;
            if (sym && sym[0] && alias && alias[0] && cxm_eqn(s + i, j - i, sym)) { cxm_o(alias); }
            else { cxm_on2(s + i, j - i); }
            i = j;
        } else { cxm_on2(s + i, 1); i = i + 1; }
    }
    return 0;
}

/* lexical normalisation: no "." or empty segments, "x/.." folded; no filesystem query */
int cxm_norm(char *in, char *out) {
    int i; int o; int seg[256]; int ns; int b; int l;
    i = 0; o = 0; ns = 0;
    if (in[0] == '/') { out[0] = '/'; o = 1; i = 1; }
    while (in[i]) {
        b = i; while (in[i] && in[i] != '/') i = i + 1;
        l = i - b;
        if (in[i] == '/') i = i + 1;
        if (l == 0) continue;
        if (l == 1 && in[b] == '.') continue;
        if (l == 2 && in[b] == '.' && in[b + 1] == '.' && ns > 0) {
            if (!(out[seg[ns - 1]] == '.' && out[seg[ns - 1] + 1] == '.' && (out[seg[ns - 1] + 2] == '/' || seg[ns - 1] + 2 == o))) {
                ns = ns - 1; o = seg[ns]; out[o] = 0; continue;
            }
        }
        if (ns > 0 || (o > 0 && out[o - 1] != '/')) { out[o] = '/'; o = o + 1; }
        if (o + l >= CXM_PATHW - 4 || ns >= 255) return 1;
        seg[ns] = o; ns = ns + 1;
        while (l > 0) { out[o] = in[b]; o = o + 1; b = b + 1; l = l - 1; }
    }
    if (o == 0) { out[0] = '.'; o = 1; }
    out[o] = 0;
    return 0;
}
int cxm_iscxpath(char *p) { int n; n = cxm_len(p); return n >= 3 && p[n - 3] == '.' && p[n - 2] == 'c' && p[n - 1] == 'x'; }
int cxm_stemof(char *p, char *out) {
    int n; int b; n = cxm_len(p); b = n;
    while (b > 0 && p[b - 1] != '/') b = b - 1;
    if (n - b >= 3 && p[n - 3] == '.' && p[n - 2] == 'c' && p[n - 1] == 'x') n = n - 3;
    return cxm_cpyn(out, p + b, n - b, CXM_NAMEW);
}
/* a cx unit: the .cx suffix, or a suffix other than .c .h .s .S .o .a and a first line that is a shebang holding
   -run (a .c script with a shebang stays C).  The file is read here and again by cxm_load; a file that cannot be
   read is not a cx unit.  Named outside the cxm_ family on purpose: the projection (tools/cx0-extract.cx) makes
   every cxm_ function public in cx/compiler/cxmod.cx, and this helper is not part of that interface. */
static int cxu_iscxunit(char *p) {
    int n; int i; char *s;
    if (cxm_iscxpath(p)) return 1;
    n = cxm_len(p);
    if (n >= 2 && p[n - 2] == '.' && (p[n - 1] == 'c' || p[n - 1] == 'h' || p[n - 1] == 's' || p[n - 1] == 'S' || p[n - 1] == 'o' || p[n - 1] == 'a')) return 0;
    n = cxm_rd(p, cxm_src, CXM_SRCMAX);
    if (n < 6) return 0;
    s = cxm_src; i = 0;
    if ((s[0] & 255) == 239 && (s[1] & 255) == 187 && (s[2] & 255) == 191) i = 3;
    if (s[i] != '#' || s[i + 1] != '!') return 0;
    i = i + 2;
    while (i + 3 < n && s[i] != '\n') {
        if (s[i] == '-' && s[i + 1] == 'r' && s[i + 2] == 'u' && s[i + 3] == 'n') return 1;
        i = i + 1;
    }
    return 0;
}
/* a module's compile path, kept for the whole process: the driver's unit cache keys on the path string, and a
   second plan in the same process (the forwarding restart) must hand out the same strings */
char cxm_pool[65536]; int cxm_npool;
char *cxm_keep(char *p) {
    int at; int n;
    at = 0;
    while (at < cxm_npool) { if (cxm_eq(cxm_pool + at, p)) return cxm_pool + at; at = at + cxm_len(cxm_pool + at) + 1; }
    n = cxm_len(p);
    if (cxm_npool + n + 1 > 65536) return 0;
    cxm_cpy(cxm_pool + cxm_npool, p, n + 1);
    cxm_npool = cxm_npool + n + 1;
    return cxm_pool + at;
}
int cxm_find(char *path) { int u; u = 0; if (cxm_on == 0) return 0 - 1; while (u < cxm_n) { if (cxm_eq(cxm_arg[u], path) || (cxm_bodysrc[u][0] && cxm_eq(cxm_bodysrc[u], path))) return u; u = u + 1; } return 0 - 1; }
int cxm_flag(char *a) {
    if (cxm_eq(a, "-cx-plan")) { cxm_wantplan = 1; return 1; }
    if (cxm_eq(a, "-cx-interface")) { cxm_wantif = 1; return 1; }
    return 0;
}

/* strip splices and comments in place in cxm_src[start..cxm_nsrc) */
static void cxm_strip_from(int start) {
    int n = cxm_nsrc; int i = start; int q; char *s = cxm_src;
    int p_bs = -1, p_sl = -1, p_dq = -1, p_sq = -1;
    while (i < n) {
        if (p_bs < i) { long r = cxm_i_ch(s + i, '\\', (long)(n - i)); p_bs = (r >= 0) ? (i + (int)r) : n; }
        if (p_sl < i) { long r = cxm_i_ch(s + i, '/', (long)(n - i)); p_sl = (r >= 0) ? (i + (int)r) : n; }
        if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(n - i)); p_dq = (r >= 0) ? (i + (int)r) : n; }
        if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(n - i)); p_sq = (r >= 0) ? (i + (int)r) : n; }
        i = p_bs;
        if (p_sl < i) i = p_sl;
        if (p_dq < i) i = p_dq;
        if (p_sq < i) i = p_sq;
        if (i >= n) break;
        if (s[i] == '\\' && i + 1 < n && s[i + 1] == '\n') { s[i] = 1; i = i + 2; continue; }
        if (s[i] == '/' && i + 1 < n && s[i + 1] == '*') {
            s[i] = ' '; s[i + 1] = ' '; i = i + 2;
            while (i < n) {
                long st = cxm_i_ch(s + i, '*', (long)(n - i));
                int end = (st >= 0) ? (i + (int)st) : n;
                while (i < end) {
                    long nl = cxm_i_ch(s + i, '\n', (long)(end - i));
                    int cnt = (nl >= 0) ? (int)nl : (end - i);
                    if (cnt > 0) cxm_i_st(s + i, ' ', (long)cnt);
                    i = i + cnt;
                    if (i < end && s[i] == '\n') i = i + 1;
                }
                if (i >= n) break;
                if (i + 1 < n && s[i + 1] == '/') { s[i] = ' '; s[i + 1] = ' '; i = i + 2; break; }
                s[i] = ' '; i = i + 1;
            }
            continue;
        }
        if (s[i] == '/' && i + 1 < n && s[i + 1] == '/') {
            long nl = cxm_i_ch(s + i, '\n', (long)(n - i));
            int cnt = (nl >= 0) ? (int)nl : (n - i);
            cxm_i_st(s + i, ' ', (long)cnt);
            i = i + cnt;
            continue;
        }
        if (s[i] == '"' || s[i] == 39) {
            q = s[i]; i = i + 1;
            while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\' && i + 1 < n) i = i + 1; i = i + 1; }
            if (i < n && s[i] == q) i = i + 1;
            continue;
        }
        i = i + 1;
    }
}
/* fast load for Phase 1 BFS: read + strip UTF-8 BOM and shebang only, no full comment stripping */
int cxm_load_fast_inner(char *path, int u) {
    int n; int i; char *s;
    n = cxm_rd(path, cxm_src, CXM_SRCMAX);
    if (n == 0 - 2) { cxm_start(u, 1); cxm_m("source too large for the module scan"); return cxm_fail(); }
    if (n < 0) return 0 - 1;
    cxm_nsrc = n; s = cxm_src; s[n] = 0;
    i = 0;
    if (n >= 3 && (s[0] & 255) == 239 && (s[1] & 255) == 187 && (s[2] & 255) == 191) { s[0] = ' '; s[1] = ' '; s[2] = ' '; i = 3; }
    if (i + 1 < n && s[i] == '#' && s[i + 1] == '!') {
        long nl = cxm_i_ch(s + i, '\n', (long)(n - i));
        int cnt = (nl >= 0) ? (int)nl : (n - i);
        cxm_i_st(s + i, ' ', (long)cnt);
    }
    return 0;
}
/* read unit u into cxm_src and clean it in place: each splice becomes \001 + its newline, comments become blanks
   (their newlines kept), a shebang line is blanked; strings and character constants are kept as they are */
int cxm_load(char *path, int u) {
    int n; int i; char *s;
    n = cxm_rd(path, cxm_src, CXM_SRCMAX);
    if (n == 0 - 2) { cxm_start(u, 1); cxm_m("source too large for the module scan"); return cxm_fail(); }
    if (n == -3) return 1;
    if (n < 0) return 0 - 1;
    cxm_nsrc = n; s = cxm_src; s[n] = 0;
    i = 0;
    /* Match E2 P0S: only a complete UTF-8 BOM at physical source start. */
    if (n >= 3 && (s[0] & 255) == 239 && (s[1] & 255) == 187 && (s[2] & 255) == 191) { s[0] = ' '; s[1] = ' '; s[2] = ' '; i = 3; }
    if (i + 1 < n && s[i] == '#' && s[i + 1] == '!') {
        long nl = cxm_i_ch(s + i, '\n', (long)(n - i));
        int cnt = (nl >= 0) ? (int)nl : (n - i);
        cxm_i_st(s + i, ' ', (long)cnt);
        i = i + cnt;
    }
    cxm_strip_from(i);
    return 0;
}
/* one token of s[i..e): an identifier or number, a string or character constant, or one punctuator; whitespace
   (and the splice mark) is skipped.  Sets cxm_tokb/cxm_tokl (0 at the end) and returns the index after it. */
int cxm_tok(char *s, int i, int e) {
    int q;
    while (i < e && (cxm_cht[(unsigned char)s[i]] & 2)) i = i + 1;
    cxm_tokb = i; cxm_tokl = 0;
    if (i >= e) return e;
    if (cxm_cht[(unsigned char)s[i]] & 1) { while (i < e && (cxm_cht[(unsigned char)s[i]] & 1)) i = i + 1; cxm_tokl = i - cxm_tokb; return i; }
    if (s[i] == '"' || s[i] == 39) {
        q = s[i]; i = i + 1;
        while (i < e && s[i] != q) { if (s[i] == '\\') i = i + 1; i = i + 1; }
        if (i < e) i = i + 1;
        cxm_tokl = i - cxm_tokb; return i;
    }
    cxm_tokl = 1; return i + 1;
}
int cxm_is(char *s, char *w) { return cxm_eqn(s + cxm_tokb, cxm_tokl, w); }
int cxm_kw(char *t, int l) {
    char *k; int i; int b; char c0;
    if (l < 3 || l > 13) return 0;
    c0 = t[0];
    if (l == 3) return c0 == 'i' && t[1] == 'n' && t[2] == 't';
    if (l == 4) {
        if (c0 == 'c') return t[1] == 'h' && t[2] == 'a' && t[3] == 'r';
        if (c0 == 'v') return t[1] == 'o' && t[2] == 'i' && t[3] == 'd';
        if (c0 == 'l') return t[1] == 'o' && t[2] == 'n' && t[3] == 'g';
        if (c0 == 'e') return t[1] == 'n' && t[2] == 'u' && t[3] == 'm';
        if (c0 == 'a') return t[1] == 'u' && t[2] == 't' && t[3] == 'o';
        return 0;
    }
    if (l == 5) {
        if (c0 == 'c') return t[1] == 'o' && t[2] == 'n' && t[3] == 's' && t[4] == 't';
        if (c0 == 's') return t[1] == 'h' && t[2] == 'o' && t[3] == 'r' && t[4] == 't';
        if (c0 == 'u') return t[1] == 'n' && t[2] == 'i' && t[3] == 'o' && t[4] == 'n';
        if (c0 == 'f') return t[1] == 'l' && t[2] == 'o' && t[3] == 'a' && t[4] == 't';
        if (c0 == '_') return t[1] == 'B' && t[2] == 'o' && t[3] == 'o' && t[4] == 'l';
        return 0;
    }
    if (l == 6) {
        if (c0 == 's') {
            if (t[1] == 't') return (t[2] == 'a' && t[3] == 't' && t[4] == 'i' && t[5] == 'c')
                                 || (t[2] == 'r' && t[3] == 'u' && t[4] == 'c' && t[5] == 't');
            if (t[1] == 'i') return (t[2] == 'g' && t[3] == 'n' && t[4] == 'e' && t[5] == 'd')
                                 || (t[2] == 'z' && t[3] == 'e' && t[4] == 'o' && t[5] == 'f');
            return 0;
        }
        if (c0 == 'e') return t[1] == 'x' && t[2] == 't' && t[3] == 'e' && t[4] == 'r' && t[5] == 'n';
        if (c0 == 'd') return t[1] == 'o' && t[2] == 'u' && t[3] == 'b' && t[4] == 'l' && t[5] == 'e';
        if (c0 == 'i') return t[1] == 'n' && t[2] == 'l' && t[3] == 'i' && t[4] == 'n' && t[5] == 'e';
        return 0;
    }
    if (l == 7) return c0 == 't' && t[1] == 'y' && t[2] == 'p' && t[3] == 'e' && t[4] == 'd' && t[5] == 'e' && t[6] == 'f';
    if (l == 8) {
        if (c0 == 'u') return t[1] == 'n' && t[2] == 's' && t[3] == 'i' && t[4] == 'g' && t[5] == 'n' && t[6] == 'e' && t[7] == 'd';
        if (c0 == 'v') return t[1] == 'o' && t[2] == 'l' && t[3] == 'a' && t[4] == 't' && t[5] == 'i' && t[6] == 'l' && t[7] == 'e';
        if (c0 == 'r') return (t[1] == 'e' && t[2] == 'g' && t[3] == 'i' && t[4] == 's' && t[5] == 't' && t[6] == 'e' && t[7] == 'r')
                           || (t[1] == 'e' && t[2] == 's' && t[3] == 't' && t[4] == 'r' && t[5] == 'i' && t[6] == 'c' && t[7] == 't');
        if (c0 == '_') return cxm_eqn(t, 8, "_Complex") || cxm_eqn(t, 8, "__inline") || cxm_eqn(t, 8, "__const") || cxm_eqn(t, 8, "__signed");
        return 0;
    }
    if (c0 != '_') return 0;
    k = "_Imaginary _Noreturn __inline__ __restrict __restrict__ __volatile__ __extension__ _Thread_local ";
    i = 0;
    while (k[i]) {
        b = i; while (k[i] != ' ') i = i + 1;
        if (i - b == l) { int j; j = 0; while (j < l && k[b + j] == t[j]) j = j + 1; if (j == l) return 1; }
        i = i + 1;
    }
    return 0;
}
/* skip a balanced group opened by the token just read (s[cxm_tokb] is the opener) */
int cxm_skipgrp(char *s, int i, int e) {
    int d; int o; int c;
    int p_op = -1, p_cl = -1, p_dq = -1, p_sq = -1;
    o = s[cxm_tokb]; c = o == '(' ? ')' : (o == '[' ? ']' : '}'); d = 1;
    while (i < e && d > 0) {
        int m;
        if (p_op < i) { long r = cxm_i_ch(s + i, o, (long)(e - i)); p_op = (r >= 0) ? (i + (int)r) : e; }
        if (p_cl < i) { long r = cxm_i_ch(s + i, c, (long)(e - i)); p_cl = (r >= 0) ? (i + (int)r) : e; }
        if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(e - i)); p_dq = (r >= 0) ? (i + (int)r) : e; }
        if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(e - i)); p_sq = (r >= 0) ? (i + (int)r) : e; }
        m = p_op;
        if (p_cl < m) m = p_cl;
        if (p_dq < m) m = p_dq;
        if (p_sq < m) m = p_sq;
        i = m;
        if (i >= e) break;
        if (s[i] == '"' || s[i] == 39) {
            char q = s[i]; i = i + 1;
            while (i < e && s[i] != q) { if (s[i] == '\\') i = i + 1; i = i + 1; }
            if (i < e) i = i + 1;
        } else if (s[i] == o) { d = d + 1; i = i + 1; }
        else { d = d - 1; i = i + 1; }
    }
    return i;
}
/* the declarator name of the declaration s[b..e): the first identifier that is not a keyword, a tag or a type
   name (an identifier followed by an identifier, '*' or "( *").  *isfn: the name is followed by '(' */
int cxm_dname(char *s, int b, int e, int *nb, int *nl, int *isfn) {
    int i; int j; int tb; int tl;
    i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        tb = cxm_tokb; tl = cxm_tokl;
        if (tl == 1 && s[tb] == '=') return 0;
        if (tl == 1 && (s[tb] == '{' || s[tb] == '[')) { i = cxm_skipgrp(s, i, e); continue; }
        if (!cxm_idch(s[tb] & 255) || (s[tb] >= '0' && s[tb] <= '9')) continue;
        if (cxm_eqn(s + tb, tl, "struct") || cxm_eqn(s + tb, tl, "union") || cxm_eqn(s + tb, tl, "enum")) {
            j = cxm_tok(s, i, e); if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) i = j;
            continue;
        }
        if (cxm_eqn(s + tb, tl, "__attribute__") || cxm_eqn(s + tb, tl, "__attribute") || cxm_eqn(s + tb, tl, "__asm__")
            || cxm_eqn(s + tb, tl, "__asm") || cxm_eqn(s + tb, tl, "asm") || cxm_eqn(s + tb, tl, "__declspec")
            || cxm_eqn(s + tb, tl, "_Alignas")) {
            j = cxm_tok(s, i, e); if (cxm_tokl == 1 && s[cxm_tokb] == '(') i = cxm_skipgrp(s, j, e);
            continue;
        }
        if (cxm_kw(s + tb, tl)) continue;
        j = cxm_tok(s, i, e);
        if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) continue;
        if (cxm_tokl == 1 && s[cxm_tokb] == '*') continue;
        if (cxm_tokl == 1 && s[cxm_tokb] == '(') { cxm_tok(s, j, e); if (cxm_tokl == 1 && s[cxm_tokb] == '*') continue; cxm_tokb = j - 1; cxm_tokl = 1; }
        *nb = tb; *nl = tl; *isfn = cxm_tokl == 1 && s[cxm_tokb] == '(';
        return 1;
    }
    return 0;
}
/* keyword w at paren/brace depth 0 of s[b..e) (before an initializer) */
int cxm_haskw(char *s, int b, int e, char *w) {
    int i; int d;
    i = b; d = 0;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        if (cxm_tokl == 1) {
            char c = s[cxm_tokb];
            if (c == '(' || c == '[' || c == '{') {
                char cl = (c == '(') ? ')' : ((c == '[') ? ']' : '}');
                int gd = 1;
                int p_op = -1, p_cl = -1, p_dq = -1, p_sq = -1;
                while (i < e && gd > 0) {
                    int m;
                    if (p_op < i) { long r = cxm_i_ch(s + i, c, (long)(e - i)); p_op = (r >= 0) ? (i + (int)r) : e; }
                    if (p_cl < i) { long r = cxm_i_ch(s + i, cl, (long)(e - i)); p_cl = (r >= 0) ? (i + (int)r) : e; }
                    if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(e - i)); p_dq = (r >= 0) ? (i + (int)r) : e; }
                    if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(e - i)); p_sq = (r >= 0) ? (i + (int)r) : e; }
                    m = p_op;
                    if (p_cl < m) m = p_cl;
                    if (p_dq < m) m = p_dq;
                    if (p_sq < m) m = p_sq;
                    i = m;
                    if (i >= e) break;
                    if (s[i] == '"' || s[i] == 39) {
                        char q = s[i]; i = i + 1;
                        while (i < e && s[i] != q) { if (s[i] == '\\') i = i + 1; i = i + 1; }
                        if (i < e) i = i + 1;
                    } else if (s[i] == c) { gd = gd + 1; i = i + 1; }
                    else { gd = gd - 1; i = i + 1; }
                }
                continue;
            }
            if (c == '=') return 0;
        }
        if (cxm_is(s, w)) return 1;
    }
    return 0;
}
int cxm_firstis(char *s, int b, int e, char *w) {
    int i; i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        if (cxm_is(s, "const") || cxm_is(s, "volatile") || cxm_is(s, "__extension__")) continue;
        return cxm_is(s, w);
    }
    return 0;
}

/* the module name grammar: seg(.seg)*, seg = [a-z_][a-z0-9_]* */
int cxm_goodname(char *w, int n) {
    int i; int st;
    if (n <= 0 || n >= CXM_NAMEW) return 0;
    i = 0; st = 1;
    while (i < n) {
        if (w[i] == '.') { if (st) return 0; st = 1; i = i + 1; continue; }
        if (st) { if (!((w[i] >= 'a' && w[i] <= 'z') || w[i] == '_')) return 0; st = 0; }
        else { if (!((w[i] >= 'a' && w[i] <= 'z') || (w[i] >= '0' && w[i] <= '9') || w[i] == '_')) return 0; }
        i = i + 1;
    }
    return st == 0;
}
/* Same file when the two normalised texts match. sy_path has no device number
   and this unit must not pull sys.fs in (-funit would copy it and the link
   would report sy_fstat twice), so both sides are compared as text: every
   path in cxm_path is already lexically normalised by cxm_norm, and the
   caller hands absolute paths. */
int cxm_canon_of_inner(char *path, char *out) {
#if !defined(UNISA_SHA256_H)
    if (cxm_reali && cxm_reali(path, out, CXM_PATHW) > 0) return 1;
#endif
    out[0] = 0;
    return 0;
}
int cxm_find_by_path_inner(char *norm, char *key, int *has_key) {
    int v = 0;
    *has_key = 0;
    while (v < cxm_n) {
        if (cxm_eq(cxm_path[v], norm)) return v;
        v = v + 1;
    }
    if (cxm_canon_of_inner(norm, key)) {
        *has_key = 1;
        v = 0;
        while (v < cxm_n) {
            if (cxm_canon[v][0] && cxm_eq(cxm_canon[v], key)) return v;
            v = v + 1;
        }
    }
    return cxm_n;
}
int cxm_samefile(char *a, char *b) {
#ifdef CXM_HOST_REALPATH
    char ra[512], rb[512];
    extern char *realpath(const char *, char *);
#endif
    if (cxm_eq(a, b)) return 1;
#ifdef CXM_HOST_REALPATH
    if (realpath(a, ra) && realpath(b, rb) && cxm_eq(ra, rb)) return 1;
#endif
    return 0;
}
/* Resolve a dependency NAME from directory DIR[0..dl): sibling first, then cxroot.tsv package root
   (same fallback as cxm_adduse), without touching cxm_cmp. */
int cxm_deps_resolve(char *dir, int dl, char *w, int wn, char *out) {
    char cand[CXM_PATHW], probe[2], cur[CXM_PATHW], file[CXM_PATHW];
    static char rbuf[CXM_IFMAX];
    int p = 0, q = 0, cl, depth, r;
    if (dl + wn + 4 >= CXM_PATHW) return 1;
    while (p < dl) cand[q++] = dir[p++];
    p = 0; while (p < wn) { cand[q++] = w[p] == '.' ? '/' : w[p]; p++; }
    cand[q++] = '.'; cand[q++] = 'c'; cand[q++] = 'x'; cand[q] = 0;
    if (cxm_norm(cand, out)) return 1;
    if (cxm_rd(out, probe, 1) >= 0) return 0;
    cl = dl;
    p = 0; while (p < cl) { cur[p] = dir[p]; p++; } cur[cl] = 0;
    depth = 0;
    while (depth < 64) {
        if (cl + 11 >= CXM_PATHW) break;
        p = 0; while (p < cl) { file[p] = cur[p]; p++; }
        cxm_cpy(file + cl, "cxroot.tsv", CXM_PATHW - cl);
        r = cxm_rd(file, rbuf, CXM_IFMAX);
        if (r >= 8 && cxm_eqn(rbuf, 8, "CXROOT1\n")) {
            int i = 8, bl = -1, bdb = 0, bde = 0;
            while (i < r) {
                int ls = i, le, pb, pe, db, k;
                while (i < r && rbuf[i] != '\n') i++;
                le = i; if (i < r) i++;
                if (le - ls < 5 || rbuf[ls] != 'R' || rbuf[ls + 1] != '\t') continue;
                pb = ls + 2; pe = pb; while (pe < le && rbuf[pe] != '\t') pe++;
                if (pe >= le) continue;
                db = pe + 1;
                if (pe - pb == wn || (pe - pb < wn && w[pe - pb] == '.')) {
                    k = 0; while (k < pe - pb && w[k] == rbuf[pb + k]) k++;
                    if (k == pe - pb && k > bl) { bl = k; bdb = db; bde = le; }
                }
            }
            if (bl >= 0 && cl + (bde - bdb) + 1 + (wn - bl) + 4 < CXM_PATHW) {
                q = 0;
                for (p = 0; p < cl; p++) cand[q++] = cur[p];
                for (p = bdb; p < bde; p++) cand[q++] = rbuf[p];
                for (p = bl; p < wn; p++) cand[q++] = (w[p] == '.') ? '/' : w[p];
                cand[q++] = '.'; cand[q++] = 'c'; cand[q++] = 'x'; cand[q] = 0;
                (void)cxm_norm(cand, out);
            }
            return 0;
        }
        if (cl == 1 && cur[0] == '/') break;
        if (cur[0] != '/' && (cl == 0 || (cl >= 3 && cur[cl - 3] == '.' && cur[cl - 2] == '.' && (cl == 3 || cur[cl - 4] == '/')))) {
            cur[cl] = '.'; cur[cl + 1] = '.'; cur[cl + 2] = '/'; cl += 3;
        } else {
            cl--; while (cl > 0 && cur[cl - 1] != '/') cl--;
        }
        cur[cl] = 0; depth++;
    }
    return 0;
}
/* Two lexical entries of one physical module resolve their `use` names
   beside their own directories, falling back to cxroot.tsv package root
   just like cxm_adduse.  Equal resolved targets may merge; any
   differing target keeps the ambiguity and is refused by the caller. */
int cxm_deps_same(char *a, char *b) {
    char da[CXM_PATHW], db[CXM_PATHW], na[CXM_PATHW], nb[CXM_PATHW], mname[CXM_NAMEW];
    int n, k, la, lb, mn;
    n = cxm_rd(a, cxm_cmp, CXM_IFMAX);
    if (n < 0) return 0;
    la = cxm_len(a); while (la > 0 && a[la - 1] != '/') la = la - 1;
    lb = cxm_len(b); while (lb > 0 && b[lb - 1] != '/') lb = lb - 1;
    if (la >= CXM_PATHW || lb >= CXM_PATHW) return 0;
    k = 0; while (k < la) { da[k] = a[k]; k = k + 1; } da[la] = 0;
    k = 0; while (k < lb) { db[k] = b[k]; k = k + 1; } db[lb] = 0;
    k = 0;
    while (k < n) {
        int start = k, end, at;
        while (k < n && cxm_cmp[k] != '\n') k = k + 1;
        end = k; if (k < n) k = k + 1;
        at = start; while (at < end && (cxm_cmp[at] == ' ' || cxm_cmp[at] == '\t')) at = at + 1;
        if (at >= end || cxm_cmp[at] != '#') continue;
        at = at + 1; while (at < end && (cxm_cmp[at] == ' ' || cxm_cmp[at] == '\t')) at = at + 1;
        if (at + 6 > end || cxm_cmp[at] != 'p' || cxm_cmp[at + 1] != 'r' || cxm_cmp[at + 2] != 'a' ||
            cxm_cmp[at + 3] != 'g' || cxm_cmp[at + 4] != 'm' || cxm_cmp[at + 5] != 'a') continue;
        at = at + 6; while (at < end && (cxm_cmp[at] == ' ' || cxm_cmp[at] == '\t')) at = at + 1;
        if (at + 5 <= end && cxm_cmp[at] == 'u' && cxm_cmp[at + 1] == 'n' && cxm_cmp[at + 2] == 'i' &&
            cxm_cmp[at + 3] == 's' && cxm_cmp[at + 4] == 'a') at = at + 5;
        else if (at + 2 <= end && cxm_cmp[at] == 'c' && cxm_cmp[at + 1] == 'x') at = at + 2;
        else continue;
        while (at < end && (cxm_cmp[at] == ' ' || cxm_cmp[at] == '\t')) at = at + 1;
        if (at + 3 > end || cxm_cmp[at] != 'u' || cxm_cmp[at + 1] != 's' || cxm_cmp[at + 2] != 'e') continue;
        at = at + 3; while (at < end && (cxm_cmp[at] == ' ' || cxm_cmp[at] == '\t')) at = at + 1;
        { int mb = at, p; while (at < end && (cxm_cmp[at] == '.' || cxm_idch(cxm_cmp[at] & 255))) at = at + 1;
          mn = at - mb;
          if (mn <= 0 || mn >= CXM_NAMEW) return 0;
          for (p = 0; p < mn; p++) mname[p] = cxm_cmp[mb + p];
          mname[mn] = 0;
          if (cxm_deps_resolve(da, la, mname, mn, na)) return 0;
          if (cxm_deps_resolve(db, lb, mname, mn, nb)) return 0;
          if (!cxm_samefile(na, nb)) return 0;
        }
    }
    return 1;
}
/* Package root (spec CX-U-7).  A use NAME with no file beside the using unit is looked up through the
   nearest ancestor directory of that unit holding cxroot.tsv: "CXROOT1\n", then rows
   "R<TAB>PREFIX<TAB>DIR\n" ('#' lines and empty lines are comments).  PREFIX is a module name; DIR is a
   directory relative to the cxroot.tsv directory: not empty, no leading or trailing '/', no empty, "."
   or ".." segment, no tab.  The longest PREFIX equal to NAME's leading dot segments maps NAME to
   DIR/<the remaining segments, '.' as '/'>.cx.  The nearest cxroot.tsv decides alone: a NAME none of its
   rows covers is not looked up further up.  A malformed file, a malformed row and a PREFIX given twice
   are refused by name; rows are never skipped.
   cxm_rootrow and cxm_rootfind return 0 with out set, 1 when no root or no row covers NAME, and -1 after
   the refusal was reported. */
int cxm_rootbad(int u, int line, char *file, char *why) {
    cxm_start(u, line); cxm_m(file); cxm_m(": "); cxm_m(why); cxm_fail(); return 0 - 1;
}
int cxm_rootrow(int u, int line, char *w, int n, char *dir, int dl, int len, char *file, char *out) {
    char cand[CXM_PATHW]; char *s; int i; int ls; int le; int pb; int pe; int db; int k; int p;
    int bl; int bdb; int bde;
    s = cxm_cmp; bl = 0 - 1; bdb = 0; bde = 0;
    if (len < 8 || !cxm_eqn(s, 8, "CXROOT1\n")) return cxm_rootbad(u, line, file, "first line is not CXROOT1");
    i = 8;
    while (i < len) {
        ls = i; while (i < len && s[i] != '\n') i = i + 1;
        le = i; if (i < len) i = i + 1; else return cxm_rootbad(u, line, file, "last row has no newline");
        if (le == ls || s[ls] == '#') continue;
        if (le - ls < 5 || s[ls] != 'R' || s[ls + 1] != '\t') return cxm_rootbad(u, line, file, "row is not R<TAB>PREFIX<TAB>DIR");
        pb = ls + 2; pe = pb; while (pe < le && s[pe] != '\t') pe = pe + 1;
        if (pe >= le) return cxm_rootbad(u, line, file, "row is not R<TAB>PREFIX<TAB>DIR");
        if (!cxm_goodname(s + pb, pe - pb)) return cxm_rootbad(u, line, file, "bad PREFIX");
        db = pe + 1;
        if (db >= le || s[db] == '/' || s[le - 1] == '/') return cxm_rootbad(u, line, file, "bad DIR");
        k = db;
        while (k < le) {                                   /* every DIR segment: not empty, not "." or "..", no tab */
            p = k; while (p < le && s[p] != '/') { if (s[p] == '\t' || (s[p] & 255) < 32) return cxm_rootbad(u, line, file, "bad DIR"); p = p + 1; }
            if (p == k || (p - k == 1 && s[k] == '.') || (p - k == 2 && s[k] == '.' && s[k + 1] == '.')) return cxm_rootbad(u, line, file, "bad DIR");
            k = p + 1;
        }
        if (pe - pb == n || (pe - pb < n && w[pe - pb] == '.')) {
            k = 0; while (k < pe - pb && w[k] == s[pb + k]) k = k + 1;
            if (k == pe - pb) {
                if (k == bl) return cxm_rootbad(u, line, file, "PREFIX given twice");
                if (k > bl) { bl = k; bdb = db; bde = le; }
            }
        }
    }
    if (bl < 0) return 1;
    if (dl + (bde - bdb) + 1 + (n - bl) + 4 >= CXM_PATHW) return cxm_rootbad(u, line, file, "module path too long");
    p = 0; k = 0; while (k < dl) { cand[p] = dir[k]; p = p + 1; k = k + 1; }
    k = bdb; while (k < bde) { cand[p] = s[k]; p = p + 1; k = k + 1; }
    k = bl; while (k < n) { cand[p] = w[k] == '.' ? '/' : w[k]; p = p + 1; k = k + 1; }
    cand[p] = '.'; cand[p + 1] = 'c'; cand[p + 2] = 'x'; cand[p + 3] = 0;
    if (cxm_norm(cand, out)) return cxm_rootbad(u, line, file, "module path too long");
    return 0;
}
int cxm_rootmatch_cached_inner(int u, int line, char *w, int n, char *out) {
    char cand[CXM_PATHW];
    int r, bl = -1, bdb = 0, bde = 0, k, p;
    for (r = 0; r < cxm_rc_nrows; r++) {
        int plen = cxm_rc_pe[r] - cxm_rc_pb[r];
        if (plen == n || (plen < n && w[plen] == '.')) {
            k = 0;
            while (k < plen && w[k] == cxm_rc_buf[cxm_rc_pb[r] + k]) k = k + 1;
            if (k == plen) {
                if (k == bl) return cxm_rootbad(u, line, cxm_rc_file, "PREFIX given twice");
                if (k > bl) { bl = k; bdb = cxm_rc_db[r]; bde = cxm_rc_de[r]; }
            }
        }
    }
    if (bl < 0) return 1;
    if (cxm_rc_fdl + (bde - bdb) + 1 + (n - bl) + 4 >= CXM_PATHW) return cxm_rootbad(u, line, cxm_rc_file, "module path too long");
    p = 0;
    for (k = 0; k < cxm_rc_fdl; k++) cand[p++] = cxm_rc_fdir[k];
    for (k = bdb; k < bde; k++) cand[p++] = cxm_rc_buf[k];
    for (k = bl; k < n; k++) cand[p++] = (w[k] == '.') ? '/' : w[k];
    cand[p] = '.'; cand[p + 1] = 'c'; cand[p + 2] = 'x'; cand[p + 3] = 0;
    if (cxm_norm(cand, out)) return cxm_rootbad(u, line, cxm_rc_file, "module path too long");
    return 0;
}
int cxm_rootparse_cache_inner(int u, int line, char *dir, int dl, int len, char *file) {
    char *s = cxm_cmp;
    int i, ls, le, pb, pe, db, k, p, nr = 0;
    if (len < 8 || !cxm_eqn(s, 8, "CXROOT1\n")) return cxm_rootbad(u, line, file, "first line is not CXROOT1");
    if (len > (int)sizeof(cxm_rc_buf)) return -2;
    i = 8;
    while (i < len) {
        ls = i; while (i < len && s[i] != '\n') i = i + 1;
        le = i; if (i < len) i = i + 1; else return cxm_rootbad(u, line, file, "last row has no newline");
        if (le == ls || s[ls] == '#') continue;
        if (le - ls < 5 || s[ls] != 'R' || s[ls + 1] != '\t') return cxm_rootbad(u, line, file, "row is not R<TAB>PREFIX<TAB>DIR");
        pb = ls + 2; pe = pb; while (pe < le && s[pe] != '\t') pe = pe + 1;
        if (pe >= le) return cxm_rootbad(u, line, file, "row is not R<TAB>PREFIX<TAB>DIR");
        if (!cxm_goodname(s + pb, pe - pb)) return cxm_rootbad(u, line, file, "bad PREFIX");
        db = pe + 1;
        if (db >= le || s[db] == '/' || s[le - 1] == '/') return cxm_rootbad(u, line, file, "bad DIR");
        k = db;
        while (k < le) {
            p = k; while (p < le && s[p] != '/') { if (s[p] == '\t' || (s[p] & 255) < 32) return cxm_rootbad(u, line, file, "bad DIR"); p = p + 1; }
            if (p == k || (p - k == 1 && s[k] == '.') || (p - k == 2 && s[k] == '.' && s[k + 1] == '.')) return cxm_rootbad(u, line, file, "bad DIR");
            k = p + 1;
        }
        if (nr >= 64) return -2;
        cxm_rc_pb[nr] = pb; cxm_rc_pe[nr] = pe; cxm_rc_db[nr] = db; cxm_rc_de[nr] = le;
        nr = nr + 1;
    }
    cxm_i_cp(cxm_rc_buf, s, (long)len);
    cxm_rc_blen = len;
    cxm_rc_nrows = nr;
    cxm_cpy(cxm_rc_file, file, CXM_PATHW);
    cxm_cpyn(cxm_rc_fdir, dir, dl, CXM_PATHW);
    cxm_rc_fdl = dl;
    cxm_rc_has = 1;
    return 0;
}
int cxm_rootfind(int u, int line, char *w, int n, char *out) {
    char dir[CXM_PATHW]; char file[CXM_PATHW]; int dl; int k; int r; int depth; int ci;
    dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    k = 0; while (k < dl) { dir[k] = cxm_path[u][k]; k = k + 1; }
    dir[dl] = 0; depth = 0;
    while (depth < 64) {                                   /* a relative unit path walks up with "../" */
        if (dl + 11 >= CXM_PATHW) return 1;
        if (cxm_rc_has && dl == cxm_rc_fdl && cxm_eq(dir, cxm_rc_fdir)) {
            return cxm_rootmatch_cached_inner(u, line, w, n, out);
        }
        for (ci = 0; ci < cxm_rc_n; ci++) {
            if (cxm_rc_hit[ci] == 0 && cxm_eq(dir, cxm_rc_dir[ci])) break;
        }
        if (ci == cxm_rc_n) {
            k = 0; while (k < dl) { file[k] = dir[k]; k = k + 1; }
            cxm_cpy(file + dl, "cxroot.tsv", CXM_PATHW - dl);
            r = cxm_rd(file, cxm_cmp, CXM_IFMAX);
            if (r >= 0) {
                int pr = cxm_rootparse_cache_inner(u, line, dir, dl, r, file);
                if (pr == 0) return cxm_rootmatch_cached_inner(u, line, w, n, out);
                if (pr == -1) return -1;
                return cxm_rootrow(u, line, w, n, dir, dl, r, file, out);
            }
            if (r == 0 - 2) return cxm_rootbad(u, line, file, "too large");
            if (r != 0 - 1) return cxm_rootbad(u, line, file, "read error");
            if (cxm_rc_n < 32) {
                cxm_cpy(cxm_rc_dir[cxm_rc_n], dir, CXM_PATHW);
                cxm_rc_hit[cxm_rc_n] = 0;
                cxm_rc_n = cxm_rc_n + 1;
            }
        }
        if (dl == 1 && dir[0] == '/') return 1;            /* "/" searched */
        if (dir[0] != '/' && (dl == 0 || (dl >= 3 && dir[dl - 3] == '.' && dir[dl - 2] == '.' && (dl == 3 || dir[dl - 4] == '/')))) {
            dir[dl] = '.'; dir[dl + 1] = '.'; dir[dl + 2] = '/'; dl = dl + 3;
        } else {
            dl = dl - 1; while (dl > 0 && dir[dl - 1] != '/') dl = dl - 1;
        }
        dir[dl] = 0; depth = depth + 1;
    }
    return 1;
}
/* `#pragma unisa use NAME` in unit u at line: resolve beside the using file and add the module */
/* `#pragma unisa use NAME` (optionally `NAME::sym as alias`) in unit u at line */
int cxm_adduse(int u, char *w, int n, int line, char *sym, int sn, char *alias, int an) {
    char cand[CXM_PATHW]; char norm[CXM_PATHW]; char ckey[CXM_PATHW]; int has_ckey = 0; int dl; int k; int v; int p;
    int rr = -1; char rroot[CXM_PATHW]; rroot[0] = 0;
    if (!cxm_goodname(w, n)) { cxm_start(u, line); cxm_m("bad module name \""); cxm_mn(w, n); cxm_m("\""); return cxm_fail(); }
    if (cxm_eqn(w, n, "std") || cxm_eqn(w, n, "std.cx")) return 0;        /* the prelude: always there */
    if (n > 4 && w[0] == 's' && w[1] == 't' && w[2] == 'd' && w[3] == '.') {
        cxm_start(u, line); cxm_m("unknown std module "); cxm_mn(w, n); return cxm_fail();
    }
    v = 0; while (v < cxm_n && !(cxm_name[v][0] && cxm_eqn(w, n, cxm_name[v]))) v = v + 1; /* cxm_name[v][0] */
    if (v == cxm_n) { /* cxm_name[v][0] */
    dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    if (dl + n + 4 >= CXM_PATHW) { cxm_start(u, line); cxm_m("module path too long"); return cxm_fail(); }
    p = 0; k = 0;
    while (k < dl) { cand[p] = cxm_path[u][k]; p = p + 1; k = k + 1; }
    k = 0; while (k < n) { cand[p] = w[k] == '.' ? '/' : w[k]; p = p + 1; k = k + 1; }
    cand[p] = '.'; cand[p + 1] = 'c'; cand[p + 2] = 'x'; cand[p + 3] = 0;
    if (cxm_norm(cand, norm)) { cxm_start(u, line); cxm_m("module path too long"); return cxm_fail(); }
    v = cxm_find_by_path_inner(norm, ckey, &has_ckey);
    if (v == cxm_n && cxm_rd(norm, cxm_cmp, 1) == 0 - 1) {     /* nothing beside the unit: the package root */
        char rnorm[CXM_PATHW];
        rr = cxm_rootfind(u, line, w, n, rnorm);
        if (rr < 0) return 1;
        if (rr == 0) { cxm_cpy(rroot, rnorm, CXM_PATHW); cxm_cpy(norm, rnorm, CXM_PATHW); v = cxm_find_by_path_inner(norm, ckey, &has_ckey); }
    }
    if (v < cxm_n && !cxm_eq(cxm_path[v], norm) && !cxm_deps_same(cxm_path[v], norm)) {
        cxm_start(u, line); cxm_m("module "); cxm_mn(w, n); cxm_m(" has two lexical entries: ");
        cxm_m(cxm_path[v]); cxm_m(" and "); cxm_m(norm); cxm_m(" with use dependencies"); return cxm_fail();
    }
    if (v == cxm_n) {
        char m1stem[CXM_NAMEW]; int ml;
        cxm_stemof(norm, m1stem);
        ml = cxm_len(m1stem);
        if (ml + 3 < CXM_NAMEW) {
            m1stem[ml] = '_'; m1stem[ml + 1] = 'm'; m1stem[ml + 2] = '1'; m1stem[ml + 3] = 0;
            k = 0; while (k < cxm_rootn && (k == u || !cxm_eq(cxm_stem[k], m1stem))) k = k + 1;
            if (k < cxm_rootn) v = k;
        }
    }
    if (v == cxm_n) {
        int rn = cxm_rd(norm, cxm_cmp, (int)sizeof(cxm_cmp));
        if (rn == 0 - 1) {
            cxm_start(u, line); cxm_m("CXM-E102 module not found: "); cxm_mn(w, n); cxm_m(": no file "); cxm_m(norm);
            cxm_m("; searched "); cxm_m(norm);
            if (rr == 0) { cxm_m(" and package root "); cxm_m(rroot); }
            else cxm_m("; no cxroot.tsv in any ancestor directory");
            k = 0; while (k < n && w[k] != '.') k = k + 1;
            if (k == n) cxm_m("; the package table matches leading segments only: for a single-segment name add a whole-name row R<TAB>NAME<TAB>DIR to cxroot.tsv or use a two-segment prefix");
            return cxm_fail();
        }
        /* Realpath identity dedup first, then whole-file content-hash + same-module/stem mirror dedup (G3; never prefix-hash on truncation rn == -2) */
        {
            char rc_key[CXM_PATHW];
            if (has_ckey) cxm_cpy(rc_key, ckey, CXM_PATHW);
            else cxm_canon_of_inner(norm, rc_key);
            int rk = 0;
            while (rk < cxm_n) {
                if (cxm_canon[rk][0] && cxm_eq(cxm_canon[rk], rc_key)) { v = rk; break; }
                rk = rk + 1;
            }
        }
        unsigned long long fh = 1469598103934665603ULL;
        if (v == cxm_n && rn >= 0) {
            char mstem[CXM_NAMEW];
            cxm_stemof(norm, mstem);
            int bi = 0;
            while (bi < rn) { fh = (fh ^ (unsigned long long)(unsigned char)cxm_cmp[bi]) * 1099511628211ULL; bi = bi + 1; }
            int mk = 0;
            while (mk < cxm_n) {
                if (cxm_flen[mk] == rn && cxm_fhash[mk] == fh &&
                    ((cxm_name[mk][0] && cxm_eqn(w, n, cxm_name[mk])) || cxm_eq(cxm_stem[mk], mstem))) {
                    v = mk;
                    break;
                }
                mk = mk + 1;
            }
        }
        if (v == cxm_n && rn >= 0) { cxm_fhash[v] = fh; cxm_flen[v] = rn; }
    }
    if (v == cxm_n) {
        if (cxm_n >= CXM_MAXU) { cxm_start(u, line); cxm_m("more than "); cxm_md(CXM_MAXU); cxm_m(" units in one program"); return cxm_fail(); }
        cxm_cpy(cxm_path[v], norm, CXM_PATHW); cxm_arg[v] = cxm_keep(norm);
        if (has_ckey) cxm_cpy(cxm_canon[v], ckey, CXM_PATHW);
        else cxm_canon_of_inner(norm, cxm_canon[v]);
        if (cxm_arg[v] == 0) { cxm_start(u, line); cxm_m("too many module paths in one process"); return cxm_fail(); }
        cxm_cpyn(cxm_name[v], w, n, CXM_NAMEW); cxm_stemof(norm, cxm_stem[v]);
        cxm_iscx[v] = 1; cxm_lib[v] = 0; cxm_nuse[v] = 0;
        cxm_n = cxm_n + 1;
    }
    } /* cxm_name[v][0] reuse */
    if (!cxm_lib[v]) cxm_cpyn(cxm_name[v], w, n, CXM_NAMEW);   /* a command-line unit used by name takes that name */
    cxm_lib[v] = 1;
    k = 0;
    while (k < cxm_nuse[u]) {
        if (cxm_use[u][k] == v && cxm_eqsn(cxm_usym[u][k], sym, sn) &&
            cxm_eqsn(cxm_ualias[u][k], alias, an)) return 0;
        {
            char *loc_new = (an > 0) ? alias : (sn > 0 ? sym : 0);
            int loc_new_n = (an > 0) ? an : sn;
            char *loc_old = cxm_ualias[u][k][0] ? cxm_ualias[u][k] : (cxm_usym[u][k][0] ? cxm_usym[u][k] : 0);
            if (loc_new && loc_new_n > 0 && loc_old && cxm_eqsn(loc_old, loc_new, loc_new_n)) {
                cxm_start(u, line); cxm_m("CXM-E103 duplicate local binding "); cxm_mn(loc_new, loc_new_n); return cxm_fail();
            }
        }
        k = k + 1;
    }
    { int distinct = 0, z = 0;
      while (z < cxm_nuse[u]) { int q = 0, seen = 0; while (q < z) { if (cxm_use[u][q] == cxm_use[u][z]) { seen = 1; break; } q++; } if (!seen) distinct++; z++; }
      if (v == cxm_n || distinct < CXM_MAXUSE) { }
      else if (distinct >= CXM_MAXUSE) { cxm_start(u, line); cxm_m("more than 48 uses in one unit"); return cxm_fail(); }
    }
    if (cxm_nuse[u] >= CXM_MAXDECL) { cxm_start(u, line); cxm_m("too many use declarations in one unit"); return cxm_fail(); }
    cxm_use[u][cxm_nuse[u]] = v;
    cxm_uline[u][cxm_nuse[u]] = line;
    cxm_cpyn(cxm_usym[u][cxm_nuse[u]], sym, sn, CXM_SYMW);
    cxm_cpyn(cxm_ualias[u][cxm_nuse[u]], alias, an, CXM_SYMW);
    cxm_nuse[u] = cxm_nuse[u] + 1;
    return 0;
}
/* a word on a directive line: the next run of non-blank bytes */
int cxm_word(char *s, int i, int e, int *wb) {
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    *wb = i;
    while (i < e && (s[i] & 255) > 32) i = i + 1;
    return i;
}
int cxm_id(char *s, int i, int e, int *wb) {
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    *wb = i;
    while (i < e && cxm_idch(s[i] & 255)) i = i + 1;
    return i;
}
/* the operand of `#pragma unisa export` at s[i..e): NAME[,NAME...], identifiers only, into cxm_exp */
int cxm_exportline(int u, int line, int i, int e) {
    char *s; int b; int k; int q;
    s = cxm_src;
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    if (i >= e) { cxm_start(u, line); cxm_m("unisa export takes a name"); return cxm_fail(); }
    if (!cxm_modseen) { cxm_start(u, line); cxm_m("export outside module"); return cxm_fail(); }
    while (1) {
        while (i < e && (s[i] & 255) <= 32) i = i + 1;
        b = i; while (i < e && cxm_idch(s[i] & 255)) i = i + 1;
        q = i; while (q < e && (s[q] & 255) <= 32) q = q + 1;
        if (i == b || i - b >= CXM_SYMW || (q < e && s[q] != ',')) {
            if (i > b && i - b < CXM_SYMW) b = q;    /* a good name followed by something else: name that */
            q = b; while (q < e && (s[q] & 255) > 32) q = q + 1;
            cxm_start(u, line); cxm_m("bad export name \""); cxm_mn(s + b, q - b); cxm_m("\""); return cxm_fail();
        }
        k = 0;
        while (k < cxm_nexp) {
            if (cxm_eqn(s + b, i - b, cxm_exp[k])) {
                cxm_start(u, line); cxm_m("module "); cxm_m(cxm_stem[u]); cxm_m(" exports "); cxm_mn(s + b, i - b); cxm_m(" twice"); return cxm_fail();
            }
            k = k + 1;
        }
        if (cxm_nexp >= CXM_MAXEXP) {
            cxm_start(u, line); cxm_m("module "); cxm_m(cxm_stem[u]); cxm_m(" has more than "); cxm_md(CXM_MAXEXP); cxm_m(" exports"); return cxm_fail();
        }
        cxm_cpyn(cxm_exp[cxm_nexp], s + b, i - b, CXM_SYMW); cxm_nexp = cxm_nexp + 1;
        if (q >= e) return 0;
        i = q + 1;
    }
}
int cxm_exported(char *nm, int nl) { int k; k = 0; while (k < cxm_nexp) { if (cxm_eqn(nm, nl, cxm_exp[k])) return 1; k = k + 1; } return 0; }
/* ---- `#pragma unisa safe` (plans/v0.0.77.md 2.3, P5): use after free (E2) and double free (E2b) by a structured,
   intraprocedural walk of each function body of a safe unit.  The rules are those of tools/own-flow.cx (the oracle,
   tests/cases/own-flow/expected.tsv): subjects are local names (parameters included) handed alone to free, mm_free
   or a one-line releaser macro; a name is freed after its release until it is assigned as a whole, declared again or
   its address is taken; any later occurrence is E2, a second release E2b; branches, case groups, loop exits and goto
   labels join their predecessors (freed on any is freed); a loop body is read twice when the back edge adds a
   release; return, break, continue, goto and no-return calls end a path.  `#pragma unisa unsafe NAME` exempts a
   function.  Limits (silent misses): aliases, fields, globals, function pointers, cross-function transfer; the
   `own-flow: releases` comment of the prototype has no product form (comments are blanked before the scan).
   Only a unit that declares safe reaches cxf_unit.
   Capacity (plans/v0.0.78.md items 1-3): a limit is never a silent pass, each one refuses the unit by name.
     65536 tokens, 4096 nested brackets, unbalanced brackets (also across #if branches, whose directive lines
       are blank): "unisa safe: too large or unbalanced for the flow check in unit"
     64 released names per function (CXF_V): "more than 64 released names for the flow check in FUNC"
     32 goto labels per function (CXF_L): "more than 32 goto labels for the flow check in FUNC"
     64 nested loops and switches (CXF_D): "loops or switches nested deeper than 64 for the flow check in FUNC"
     goto: the body is walked again until the label states are stable, at most 64 walks (CXF_GP):
       "goto labels not stable after 64 walks for the flow check in FUNC"
     256 live shadowing declarations (CXF_SH): "more than 256 shadowing declarations for the flow check in FUNC"
     512 flow states (CXF_S): "FUNC is too deep for the flow check"
   A declaration in an inner block gives the name its own slot: the outer state is saved and comes back when the
   block ends.  The operand of sizeof (with or without parentheses) is not a use. ---- */
#define CXF_T 65536
#define CXF_V 64
#define CXF_D 64
#define CXF_L 32
#define CXF_S 512
#define CXF_NR 256
#define CXF_GP 64
#define CXF_SH 256
static int cxf_k[CXF_T]; static int cxf_o[CXF_T]; static int cxf_n[CXF_T]; static int cxf_ln[CXF_T]; static int cxf_mt[CXF_T];
static int cxf_nt; static int cxf_stk[4096];
static int cxf_nro[CXF_NR]; static int cxf_nrn[CXF_NR]; static int cxf_nnr;
static int cxf_vo[CXF_V]; static int cxf_vl[CXF_V]; static int cxf_vd[CXF_V]; static int cxf_nv;
/* flow states: slot 0 is the current state, 1..CXF_L the goto labels, the rest a stack for joins */
static int cxf_st[CXF_S][CXF_V]; static int cxf_fl[CXF_S][CXF_V]; static int cxf_dd[CXF_S]; static int cxf_ns; static int cxf_over;
static int cxf_frk[CXF_D]; static int cxf_frdef[CXF_D]; static int cxf_frb[CXF_D]; static int cxf_frc[CXF_D]; static int cxf_fre[CXF_D]; static int cxf_nfr;
static int cxf_lbo[CXF_L]; static int cxf_lbn[CXF_L]; static int cxf_nlb;
static int cxf_depth; static int cxf_hit; static int cxf_hv; static int cxf_hl; static int cxf_fo; static int cxf_fn;
/* shadowing: the outer state of a name declared again in a deeper block, restored when that block ends */
static int cxf_shv[CXF_SH]; static int cxf_shs[CXF_SH]; static int cxf_shf[CXF_SH]; static int cxf_shd[CXF_SH]; static int cxf_nsh;
/* label states before a goto walk, to see whether another walk can change them */
static int cxf_gs[CXF_L + 1][CXF_V]; static int cxf_gd[CXF_L + 1];
/* the first capacity limit met (1 states, 2 names, 3 labels, 4 nesting, 5 goto walks, 6 shadowing) */
static int cxf_ov(int r) { if (!cxf_over) cxf_over = r; return 0; }
static int cxf_sk(char *s, int j, int e) { while (j < e && (s[j] == ' ' || s[j] == '\t')) j = j + 1; return j; }
static int cxf_wd(char *s, int j, int e) { while (j < e && cxm_idch(s[j] & 255)) j = j + 1; return j; }
static int cxf_isrel(char *p, int n) {
    int r;
    if (cxm_eqn(p, n, "free") || cxm_eqn(p, n, "mm_free")) return 1;
    r = 0; while (r < cxf_nrel) { if (cxm_eqn(p, n, cxf_rel[r])) return 1; r = r + 1; }
    return 0;
}
/* `#define NAME(x) R(x)` with R a releaser, an optional `;`; s[b..e) follows the word define */
static int cxf_define(char *s, int b, int e) {
    int j; int a; int nb; int pa; int pb; int ra; int rb; int k;
    j = cxf_sk(s, b, e); a = j; j = cxf_wd(s, j, e); nb = j;
    if (nb == a || j >= e || s[j] != '(') return 0;
    j = cxf_sk(s, j + 1, e); pa = j; j = cxf_wd(s, j, e); pb = j; j = cxf_sk(s, j, e);
    if (pb == pa || j >= e || s[j] != ')') return 0;
    j = cxf_sk(s, j + 1, e); ra = j; j = cxf_wd(s, j, e); rb = j;
    if (!cxf_isrel(s + ra, rb - ra)) return 0;
    j = cxf_sk(s, j, e);
    if (j >= e || s[j] != '(') return 0;
    j = cxf_sk(s, j + 1, e);
    if (j + (pb - pa) > e) return 0;
    k = 0; while (k < pb - pa) { if (s[j + k] != s[pa + k]) return 0; k = k + 1; }
    j = cxf_sk(s, j + (pb - pa), e);
    if (j >= e || s[j] != ')') return 0;
    j = cxf_sk(s, j + 1, e);
    if (j < e && s[j] == ';') j = cxf_sk(s, j + 1, e);
    if (j < e && s[j] != '\n' && s[j] != '\r') return 0;
    if (nb - a < CXM_SYMW && cxf_nrel < CXF_R) { cxm_cpyn(cxf_rel[cxf_nrel], s + a, nb - a, CXM_SYMW); cxf_nrel = cxf_nrel + 1; }
    return 0;
}
static int cxf_tis(int i, char *w) { return i >= 0 && i < cxf_nt && cxm_eqn(cxm_src + cxf_o[i], cxf_n[i], w); }
static int cxf_tp(int i, int c) { return i >= 0 && i < cxf_nt && cxf_k[i] == 2 && cxm_src[cxf_o[i]] == c; }
static int cxf_tid(int i) { return i >= 0 && i < cxf_nt && cxf_k[i] == 1; }
static int cxf_same(int i, int o, int n) {
    int k;
    if (cxf_n[i] != n) return 0;
    k = 0; while (k < n) { if (cxm_src[cxf_o[i] + k] != cxm_src[o + k]) return 0; k = k + 1; }
    return 1;
}
/* tokens of the cleaned unit (comments and directive lines are blanks already); 1 bracket mismatch or too many */
static int cxf_lex(void) {
    char *s; int n; int i; int line; int c; int q; int sp; int k; int o;
    s = cxm_src; n = cxm_nsrc; i = 0; line = 1; cxf_nt = 0;
    while (i < n) {
        c = s[i] & 255;
        if (c == '\n') { line = line + 1; i = i + 1; continue; }
        if (c <= 32) { i = i + 1; continue; }
        if (cxf_nt >= CXF_T) return 1;
        cxf_o[cxf_nt] = i; cxf_ln[cxf_nt] = line; cxf_mt[cxf_nt] = 0 - 1;
        if (c == '"' || c == '\'') {
            q = c; i = i + 1;
            while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\') i = i + 1; i = i + 1; }
            i = i + 1; cxf_k[cxf_nt] = 3;
        } else if ((cxm_cht[c] & 1) && !(cxm_cht[c] & 4)) {
            while (i < n && (cxm_cht[(unsigned char)s[i]] & 1)) i = i + 1;
            cxf_k[cxf_nt] = 1;
        } else if (cxm_cht[c] & 4) {
            while (i < n && ((cxm_cht[(unsigned char)s[i]] & 1) || s[i] == '.')) i = i + 1;
            cxf_k[cxf_nt] = 3;
        } else { i = i + 1; cxf_k[cxf_nt] = 2; }
        cxf_n[cxf_nt] = i - cxf_o[cxf_nt];
        cxf_nt = cxf_nt + 1;
    }
    sp = 0; k = 0;
    while (k < cxf_nt) {
        if (cxf_k[k] == 2) {
            c = s[cxf_o[k]];
            if (c == '(' || c == '[' || c == '{') { if (sp >= 4096) return 1; cxf_stk[sp] = k; sp = sp + 1; }
            else if (c == ')' || c == ']' || c == '}') { if (sp <= 0) return 1; sp = sp - 1; o = cxf_stk[sp]; cxf_mt[o] = k; cxf_mt[k] = o; }
        }
        k = k + 1;
    }
    return sp != 0;
}
static int cxf_releaser(int i) { return cxf_tid(i) && cxf_isrel(cxm_src + cxf_o[i], cxf_n[i]); }
/* releaser call at I: the token of its single plain-name argument (parentheses and one cast stripped), or -1 */
static int cxf_relarg(int i) {
    int a; int e; int c; int j; int typ;
    if (!cxf_releaser(i) || !cxf_tp(i + 1, '(') || cxf_mt[i + 1] < 0 || cxf_tp(i - 1, '.') || cxf_tp(i - 1, '>')) return 0 - 1;
    a = i + 2; e = cxf_mt[i + 1] - 1;
    while (a < e && cxf_tp(a, '(') && cxf_mt[a] == e) { a = a + 1; e = e - 1; }
    if (a < e && cxf_tp(a, '(') && cxf_mt[a] > a && cxf_mt[a] < e && cxf_tid(a + 1)) {
        c = cxf_mt[a]; typ = 1; j = a + 1;
        while (j < c) { if (!(cxf_tid(j) || cxf_tp(j, '*'))) typ = 0; j = j + 1; }
        if (typ) a = c + 1;
        while (a < e && cxf_tp(a, '(') && cxf_mt[a] == e) { a = a + 1; e = e - 1; }
    }
    if (a == e && cxf_tid(a)) return a;
    return 0 - 1;
}
static int cxf_has(int i, char *w) {
    int n; int j; int k;
    n = 0; while (w[n]) n = n + 1;
    if (!cxf_tid(i)) return 0;
    j = 0;
    while (j + n <= cxf_n[i]) { k = 0; while (k < n && cxm_src[cxf_o[i] + j + k] == w[k]) k = k + 1; if (k == n) return 1; j = j + 1; }
    return 0;
}
static int cxf_locnr(int i) { int r; r = 0; while (r < cxf_nnr) { if (cxf_same(i, cxf_nro[r], cxf_nrn[r])) return 1; r = r + 1; } return 0; }
static int cxf_noret(int i) {
    return cxf_tis(i, "exit") || cxf_tis(i, "abort") || cxf_tis(i, "_exit") || cxf_tis(i, "_Exit") || cxf_tis(i, "sy_exit") ||
           cxf_tis(i, "die") || cxf_tis(i, "fatal") || cxf_tis(i, "longjmp") || cxf_tis(i, "siglongjmp") || cxf_has(i, "panic") ||
           cxf_has(i, "die_") || cxf_has(i, "fatal_") || cxf_has(i, "_die") || cxf_locnr(i);
}
static int cxf_kw(int i) {
    return cxf_tis(i, "return") || cxf_tis(i, "else") || cxf_tis(i, "case") || cxf_tis(i, "do") || cxf_tis(i, "sizeof") || cxf_tis(i, "goto");
}
static int cxf_var(int i, int add) {
    int v;
    v = 0; while (v < cxf_nv) { if (cxf_same(i, cxf_vo[v], cxf_vl[v])) return v; v = v + 1; }
    if (!add) return 0 - 1;
    if (cxf_nv >= CXF_V) { cxf_ov(2); return 0 - 1; }
    cxf_vo[cxf_nv] = cxf_o[i]; cxf_vl[cxf_nv] = cxf_n[i]; cxf_vd[cxf_nv] = 0; cxf_st[0][cxf_nv] = 0; cxf_fl[0][cxf_nv] = 0;
    cxf_nv = cxf_nv + 1;
    return cxf_nv - 1;
}
/* the first finding of the unit (kind 1 E2, 2 E2b); nothing at an unreachable point */
static int cxf_report(int v, int line, int kind) {
    if (cxf_dd[0] || cxf_hit) return 0;
    cxf_hit = kind; cxf_hv = v; cxf_hl = line;
    return 0;
}
static int cxf_cpy(int a, int b) {
    cxm_i_cp(cxf_st[a], cxf_st[b], (long)sizeof(cxf_st[a]));
    cxm_i_cp(cxf_fl[a], cxf_fl[b], (long)sizeof(cxf_fl[a]));
    cxf_dd[a] = cxf_dd[b];
    return 0;
}
static int cxf_join(int a, int b) {
    int v;
    if (cxf_dd[b]) return 0;
    if (cxf_dd[a]) return cxf_cpy(a, b);
    v = 0; while (v < cxf_nv) { if (!cxf_st[a][v] && cxf_st[b][v]) { cxf_st[a][v] = 1; cxf_fl[a][v] = cxf_fl[b][v]; } v = v + 1; }
    return 0;
}
static int cxf_kill(int a) {
    cxm_i_st(cxf_st[a], 0, (long)sizeof(cxf_st[a]));
    cxm_i_st(cxf_fl[a], 0, (long)sizeof(cxf_fl[a]));
    cxf_dd[a] = 1;
    return 0;
}
static int cxf_adds(int a, int b) {
    int v;
    if (cxf_dd[b]) return 0;
    v = 0; while (v < cxf_nv) { if (cxf_st[b][v] && (cxf_dd[a] || !cxf_st[a][v])) return 1; v = v + 1; }
    return 0;
}
static int cxf_new(void) { if (cxf_ns >= CXF_S) { cxf_ov(1); return CXF_S - 1; } cxf_ns = cxf_ns + 1; return cxf_ns - 1; }
/* a declaration of V at the current depth: a deeper block saves the outer state of V first */
static int cxf_shadow(int v) {
    if (cxf_vd[v] >= cxf_depth) return 0;
    if (cxf_nsh >= CXF_SH) { cxf_ov(6); return 0; }
    cxf_shv[cxf_nsh] = v; cxf_shs[cxf_nsh] = cxf_st[0][v]; cxf_shf[cxf_nsh] = cxf_fl[0][v]; cxf_shd[cxf_nsh] = cxf_vd[v];
    cxf_nsh = cxf_nsh + 1;
    cxf_vd[v] = cxf_depth;
    return 0;
}
/* the end of the operand of the sizeof at K (not evaluated, not a use) */
static int cxf_szend(int k, int b) {
    int j;
    j = k + 1;
    if (cxf_tp(j, '(') && cxf_mt[j] > j) return cxf_mt[j] + 1;
    while (j < b && (cxf_tp(j, '*') || cxf_tp(j, '&') || cxf_tp(j, '!') || cxf_tp(j, '~') || cxf_tp(j, '-') || cxf_tp(j, '+'))) j = j + 1;
    if (j < b && cxf_tp(j, '(') && cxf_mt[j] > j) return cxf_mt[j] + 1;
    if (j < b && cxf_tid(j)) j = j + 1;
    while (j < b) {
        if ((cxf_tp(j, '[') || cxf_tp(j, '(')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
        if (cxf_tp(j, '.') && cxf_tid(j + 1)) { j = j + 2; continue; }
        if (cxf_tp(j, '-') && cxf_tp(j + 1, '>') && cxf_tid(j + 2)) { j = j + 3; continue; }
        break;
    }
    return j;
}
/* first token of the last statement before the closing brace RB, or -1 */
static int cxf_last(int lb, int rb) {
    int j;
    j = rb - 1;
    if (!cxf_tp(j, ';')) return 0 - 1;
    j = j - 1;
    while (j > lb) {
        if ((cxf_tp(j, ')') || cxf_tp(j, ']')) && cxf_mt[j] >= 0) { j = cxf_mt[j] - 1; continue; }
        if (cxf_tp(j, ';') || cxf_tp(j, '{') || cxf_tp(j, '}')) break;
        j = j - 1;
    }
    return j + 1;
}
static int cxf_isdecl(int k) {
    if (!(cxf_tp(k + 1, ';') || cxf_tp(k + 1, ',') || cxf_tp(k + 1, '=') || cxf_tp(k + 1, '[') || cxf_tp(k + 1, ')'))) return 0;
    if (cxf_tid(k - 1) && !cxf_kw(k - 1)) return 1;
    return cxf_tp(k - 1, '*') && (cxf_tid(k - 2) || cxf_tp(k - 2, '*') || cxf_tp(k - 2, ',')) && !cxf_kw(k - 2);
}
static int cxf_local(int i, int lb, int rb) {
    int k;
    k = lb; if (cxf_tp(lb - 1, ')') && cxf_mt[lb - 1] > 0) k = cxf_mt[lb - 1];
    while (k < rb) { if (cxf_tid(k) && cxf_same(k, cxf_o[i], cxf_n[i]) && cxf_isdecl(k)) return 1; k = k + 1; }
    return 0;
}
static int cxf_stmt(int i, int rb);
static int cxf_send(int i, int rb) {
    int j;
    j = i;
    while (j < rb) {
        if ((cxf_tp(j, '(') || cxf_tp(j, '[') || cxf_tp(j, '{')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
        if (cxf_tp(j, ';') || cxf_tp(j, '}')) return j;
        j = j + 1;
    }
    return rb;
}
/* tokens [A, B) in source order: releases, uses, reassignments */
static int cxf_expr(int a, int b) {
    int k; int s; int v; int as; int de; int da; int ad; int sz;
    k = a;
    while (k < b) {
        if (cxf_tis(k, "sizeof")) { k = cxf_szend(k, b); continue; }
        s = cxf_relarg(k);
        if (s >= 0) {
            v = cxf_var(s, 0);
            if (v >= 0) {
                if (cxf_st[0][v]) cxf_report(v, cxf_ln[s], 2);
                else { cxf_st[0][v] = 1; cxf_fl[0][v] = cxf_ln[s]; }
            }
            k = cxf_mt[k + 1] + 1; continue;
        }
        if (cxf_tid(k) && !cxf_tp(k + 1, '(')) {
            v = cxf_var(k, 0);
            if (v < 0 || cxf_tp(k - 1, '.') || (cxf_tp(k - 1, '>') && cxf_tp(k - 2, '-'))) { k = k + 1; continue; }
            as = cxf_tp(k + 1, '=') && !cxf_tp(k + 2, '=');
            de = (cxf_tp(k + 1, ';') || cxf_tp(k + 1, ',') || cxf_tp(k + 1, '=') || cxf_tp(k + 1, '[')) &&
                 ((cxf_tid(k - 1) && !cxf_kw(k - 1)) || (cxf_tp(k - 1, '*') && (cxf_tid(k - 2) || cxf_tp(k - 2, '*') || cxf_tp(k - 2, ',')) && !cxf_kw(k - 2)));
            da = as && cxf_tp(k - 1, '*') && !de;
            ad = cxf_tp(k - 1, '&') && !(cxf_tid(k - 2) || cxf_tp(k - 2, ')') || cxf_tp(k - 2, ']') || (k >= 2 && cxf_k[k - 2] == 3));
            sz = cxf_tis(k - 1, "sizeof") || (cxf_tp(k - 1, '(') && cxf_tis(k - 2, "sizeof"));
            if (sz) { k = k + 1; continue; }
            if (de) cxf_shadow(v);
            if (de || ad || (as && !da && !cxf_tp(k - 1, ']'))) { cxf_st[0][v] = 0; k = k + 1; continue; }
            if (cxf_st[0][v]) cxf_report(v, cxf_ln[k], 1);
            k = k + 1; continue;
        }
        k = k + 1;
    }
    return 0;
}
static int cxf_block(int lb) {
    int rb; int j; int nj; int v;
    rb = cxf_mt[lb]; j = lb + 1;
    cxf_depth = cxf_depth + 1;
    while (j < rb) { nj = cxf_stmt(j, rb); if (nj > j) j = nj; else j = j + 1; }
    cxf_depth = cxf_depth - 1;
    while (cxf_nsh > 0 && cxf_vd[cxf_shv[cxf_nsh - 1]] > cxf_depth) {
        cxf_nsh = cxf_nsh - 1; v = cxf_shv[cxf_nsh];
        cxf_st[0][v] = cxf_shs[cxf_nsh]; cxf_fl[0][v] = cxf_shf[cxf_nsh]; cxf_vd[v] = cxf_shd[cxf_nsh];
    }
    v = 0; while (v < cxf_nv) { if (cxf_vd[v] > cxf_depth) { cxf_st[0][v] = 0; cxf_vd[v] = 0; } v = v + 1; }
    return rb + 1;
}
static int cxf_label(int i) {
    int l;
    l = 0; while (l < cxf_nlb) { if (cxf_same(i, cxf_lbo[l], cxf_lbn[l])) return l + 1; l = l + 1; }
    if (cxf_nlb >= CXF_L) { cxf_ov(3); return 0 - 1; }
    cxf_lbo[cxf_nlb] = cxf_o[i]; cxf_lbn[cxf_nlb] = cxf_n[i]; cxf_kill(cxf_nlb + 1);
    cxf_nlb = cxf_nlb + 1;
    return cxf_nlb;
}
static int cxf_push(int kind) {
    if (cxf_nfr >= CXF_D) { cxf_ov(4); return 0 - 1; }
    cxf_frk[cxf_nfr] = kind; cxf_frdef[cxf_nfr] = 0;
    cxf_frb[cxf_nfr] = cxf_new(); cxf_kill(cxf_frb[cxf_nfr]);
    cxf_frc[cxf_nfr] = cxf_new(); cxf_kill(cxf_frc[cxf_nfr]);
    cxf_fre[cxf_nfr] = cxf_new(); cxf_cpy(cxf_fre[cxf_nfr], 0);
    cxf_nfr = cxf_nfr + 1;
    return cxf_nfr - 1;
}
/* while and for: COND [CA, CB) before every iteration, STEP [SA, SB) after it; the body is read once from the entry
   and once more from entry join back edge when the back edge adds a release; exit = entry join back edge (none for
   a loop without a condition) join every break */
static int cxf_loop(int ca, int cb, int sa, int sb, int body, int rb, int forever) {
    int m; int e; int bk; int x; int f; int end; int it;
    m = cxf_ns; end = body;
    cxf_expr(ca, cb);
    e = cxf_new(); cxf_cpy(e, 0); bk = cxf_new(); cxf_cpy(bk, 0);
    f = cxf_push(1);
    if (f < 0) { cxf_ns = m; return cxf_send(body, rb) + 1; }
    it = 0;
    while (it < 2) {
        end = cxf_stmt(body, rb);
        cxf_join(0, cxf_frc[f]);
        cxf_expr(sa, sb); cxf_expr(ca, cb);
        cxf_cpy(bk, 0);
        if (it == 1 || !cxf_adds(e, bk)) break;
        cxf_cpy(0, e); cxf_join(0, bk);
        it = it + 1;
    }
    if (forever) cxf_kill(0); else { x = cxf_new(); cxf_cpy(x, e); cxf_join(x, bk); cxf_cpy(0, x); }
    cxf_join(0, cxf_frb[f]);
    cxf_nfr = cxf_nfr - 1; cxf_ns = m;
    return end;
}
static int cxf_ever(int ca, int cb) { return ca == cb || (cb == ca + 1 && (cxf_tis(ca, "1") || cxf_tis(ca, "true"))); }
static int cxf_stmt(int i, int rb) {
    int c; int j; int e; int a; int m; int s1; int s2; int f; int it; int fall; int bk;
    if (i >= rb) return rb;
    if (cxf_tp(i, '{') && cxf_mt[i] > i) return cxf_block(i);
    if (cxf_tp(i, ';')) return i + 1;
    m = cxf_ns;
    if (cxf_tis(i, "if") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1];
        cxf_expr(i + 2, c);
        e = cxf_new(); cxf_cpy(e, 0);
        j = cxf_stmt(c + 1, rb);
        a = cxf_new(); cxf_cpy(a, 0);
        if (cxf_tis(j, "else")) { cxf_cpy(0, e); j = cxf_stmt(j + 1, rb); cxf_join(0, a); }
        else cxf_join(0, e);
        cxf_ns = m;
        return j;
    }
    if (cxf_tis(i, "while") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1];
        return cxf_loop(i + 2, c, c, c, c + 1, rb, cxf_ever(i + 2, c));
    }
    if (cxf_tis(i, "for") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1]; s1 = 0 - 1; s2 = 0 - 1; j = i + 2;
        while (j < c) {
            if ((cxf_tp(j, '(') || cxf_tp(j, '[') || cxf_tp(j, '{')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
            if (cxf_tp(j, ';')) { if (s1 < 0) s1 = j; else if (s2 < 0) s2 = j; }
            j = j + 1;
        }
        if (s1 < 0 || s2 < 0) { cxf_expr(i + 2, c); return cxf_loop(c, c, c, c, c + 1, rb, 0); }
        cxf_expr(i + 2, s1);
        return cxf_loop(s1 + 1, s2, s2 + 1, c, c + 1, rb, cxf_ever(s1 + 1, s2));
    }
    if (cxf_tis(i, "do")) {
        e = cxf_new(); cxf_cpy(e, 0); bk = cxf_new(); cxf_cpy(bk, 0);
        f = cxf_push(1); j = i + 1; c = 0 - 1;
        if (f < 0) { cxf_ns = m; return i + 1; }
        it = 0;
        while (it < 2) {
            j = cxf_stmt(i + 1, rb);
            cxf_join(0, cxf_frc[f]);
            if (cxf_tis(j, "while") && cxf_tp(j + 1, '(') && cxf_mt[j + 1] > j) { c = cxf_mt[j + 1]; cxf_expr(j + 2, c); }
            cxf_cpy(bk, 0);
            if (it == 1 || !cxf_adds(e, bk)) break;
            cxf_cpy(0, e); cxf_join(0, bk);
            it = it + 1;
        }
        cxf_cpy(0, bk);
        if (c > 0 && cxf_ever(j + 2, c)) cxf_kill(0);
        cxf_join(0, cxf_frb[f]);
        cxf_nfr = cxf_nfr - 1; cxf_ns = m;
        if (c > 0) { if (cxf_tp(c + 1, ';')) return c + 2; return c + 1; }
        return j;
    }
    if (cxf_tis(i, "switch") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1];
        cxf_expr(i + 2, c);
        if (!cxf_tp(c + 1, '{')) return cxf_stmt(c + 1, rb);
        f = cxf_push(2);
        if (f < 0) { cxf_ns = m; return cxf_mt[c + 1] + 1; }
        cxf_kill(0);
        j = cxf_block(c + 1);
        fall = cxf_new(); cxf_cpy(fall, 0);
        cxf_cpy(0, cxf_frb[f]);
        cxf_join(0, fall);
        if (!cxf_frdef[f]) cxf_join(0, cxf_fre[f]);
        cxf_nfr = cxf_nfr - 1; cxf_ns = m;
        return j;
    }
    if (cxf_tis(i, "case") || (cxf_tis(i, "default") && cxf_tp(i + 1, ':'))) {
        j = i + 1;
        f = cxf_nfr - 1; while (f >= 0 && cxf_frk[f] != 2) f = f - 1;
        if (cxf_tis(i, "case"))
            while (j < rb && !(cxf_tp(j, ':') && !cxf_tp(j + 1, ':'))) { if ((cxf_tp(j, '(') || cxf_tp(j, '[')) && cxf_mt[j] > j) j = cxf_mt[j]; j = j + 1; }
        if (f >= 0) { cxf_join(0, cxf_fre[f]); if (cxf_tis(i, "default")) cxf_frdef[f] = 1; }
        return j + 1;
    }
    if (cxf_tis(i, "return")) {
        e = cxf_send(i, rb);
        cxf_expr(i + 1, e);
        cxf_kill(0);
        if (cxf_tp(e, ';')) return e + 1;
        return e;
    }
    if ((cxf_tis(i, "break") || cxf_tis(i, "continue")) && cxf_tp(i + 1, ';')) {
        f = cxf_nfr - 1;
        if (cxf_tis(i, "continue")) while (f >= 0 && cxf_frk[f] != 1) f = f - 1;
        if (f >= 0) { if (cxf_tis(i, "break")) cxf_join(cxf_frb[f], 0); else cxf_join(cxf_frc[f], 0); }
        cxf_kill(0);
        return i + 2;
    }
    if (cxf_tis(i, "goto") && cxf_tid(i + 1)) {
        a = cxf_label(i + 1);
        if (a > 0) cxf_join(a, 0);
        cxf_kill(0);
        if (cxf_tp(i + 2, ';')) return i + 3;
        return i + 2;
    }
    if (cxf_tis(i, "else")) return i + 1;
    if (cxf_tid(i) && cxf_tp(i + 1, ':') && !cxf_tp(i + 2, ':')) {
        a = cxf_label(i);
        if (a > 0) cxf_join(0, a);
        return i + 2;
    }
    e = cxf_send(i, rb);
    cxf_expr(i, e);
    if (cxf_tid(i) && cxf_tp(i + 1, '(') && cxf_noret(i)) cxf_kill(0);
    if (cxf_tp(e, ';')) return e + 1;
    if (e > i) return e;
    return i + 1;
}
static int cxf_body(int lb, int rb) {
    int d; int s; int pass; int gt; int nl; int l; int ch;
    cxf_nv = 0; cxf_nlb = 0; gt = 0;
    d = lb + 1;
    while (d < rb) {
        s = cxf_relarg(d);
        if (s >= 0 && cxf_local(s, lb, rb)) cxf_var(s, 1);
        if (cxf_tis(d, "goto")) gt = 1;
        d = d + 1;
    }
    pass = 0;
    while (1) {
        nl = cxf_nlb; l = 1;
        while (l <= nl) { d = 0; while (d < CXF_V) { cxf_gs[l][d] = cxf_st[l][d]; d = d + 1; } cxf_gd[l] = cxf_dd[l]; l = l + 1; }
        d = 0; while (d < CXF_V) { cxf_st[0][d] = 0; cxf_fl[0][d] = 0; cxf_vd[d] = 0; d = d + 1; }
        cxf_dd[0] = 0; cxf_nfr = 0; cxf_depth = 0; cxf_ns = CXF_L + 1; cxf_nsh = 0;
        cxf_block(lb);
        pass = pass + 1;
        if (!gt || cxf_hit || cxf_over) break;
        ch = cxf_nlb != nl; l = 1;
        while (l <= nl && !ch) { d = 0; while (d < CXF_V) { if (cxf_gs[l][d] != cxf_st[l][d]) ch = 1; d = d + 1; } if (cxf_gd[l] != cxf_dd[l]) ch = 1; l = l + 1; }
        if (!ch) break;
        if (pass >= CXF_GP) { cxf_ov(5); break; }
    }
    return 0;
}
static int cxf_isuns(int nm) { int k; k = 0; while (k < cxm_nuns) { if (cxm_eqn(cxm_src + cxf_o[nm], cxf_n[nm], cxm_uns[k])) return 1; k = k + 1; } return 0; }
/* OWN-E1 of a safe unit (plans/v0.0.78.md item 5, prd_cx.md 11.7 the first message): a non-static function that
   is neither named by `#pragma unisa owns` nor exempt by `unisa unsafe`, and whose `return` hands out an owned
   block, is refused.  Name rule, flow insensitive: the owned names of a body are the identifiers assigned (or
   initialised) as a whole from a call of an allocator (the alloc and realloc names of tools/cx-own.cx), one
   parenthesised cast allowed; an escape is `return` [cast] followed by such a name alone, `(name)`, or an
   allocator call.  Known limits (no refusal): a copy into another local (q = p; return q), a block returned
   inside a larger expression or through a field, a helper that allocates for the caller.  More than 64 owned
   names in one function refuses by name. */
static int cxf_isalloc(int i) {
    if (!cxf_tid(i) || !cxf_tp(i + 1, '(')) return 0;
    return cxf_tis(i, "malloc") || cxf_tis(i, "calloc") || cxf_tis(i, "strdup") || cxf_tis(i, "cx_read") || cxf_tis(i, "mm_alloc")
        || cxf_tis(i, "mm_zalloc") || cxf_tis(i, "mm_strdup") || cxf_tis(i, "realloc") || cxf_tis(i, "mm_grow");
}
/* token j, past an optional cast `( ... )` followed by an identifier or `(`; `(name)` alone is not a cast */
static int cxf_skcast(int j) {
    if (cxf_tp(j, '(') && cxf_mt[j] > j && (cxf_tid(cxf_mt[j] + 1) || cxf_tp(cxf_mt[j] + 1, '(')) && !(cxf_tid(j + 1) && cxf_mt[j] == j + 2 && !cxf_tid(j + 3)))
        return cxf_mt[j] + 1;
    return j;
}
static int cxf_e1same(int a, int b, int n) { int i; i = 0; while (i < n) { if (cxm_src[a + i] != cxm_src[b + i]) return 0; i = i + 1; } return 1; }
static int cxf_e1attr(int i) { return cxf_tis(i, "__attribute__") || cxf_tis(i, "__asm__") || cxf_tis(i, "__asm") || cxf_tis(i, "asm"); }
/* the ) of the parameter list before a body whose last token is e: trailing __attribute__((...)) and __asm__(...) are
   skipped; -1 when something was skipped and no parameter list with a name is left (refused by name, not misnamed) */
static int cxf_e1tail(int e) {
    int s; s = 0;
    while (cxf_tp(e, ')') && cxf_mt[e] > 0 && cxf_e1attr(cxf_mt[e] - 1)) { e = cxf_mt[e] - 2; s = 1; }
    if (s && !(cxf_tp(e, ')') && cxf_mt[e] > 0 && cxf_tid(cxf_mt[e] - 1))) return -1;
    return e;
}
/* *NAME = ALLOC writes through NAME (an output parameter), it does not make NAME an owned name */
static int cxf_e1deref(int j) {
    return cxf_tp(j - 1, '*') && (j < 2 || cxf_tp(j - 2, ';') || cxf_tp(j - 2, '{') || cxf_tp(j - 2, '}') || cxf_tp(j - 2, ')') || cxf_tis(j - 2, "else"));
}
static int cxf_e1(int u) {
    int k; int d; int nm; int rb; int b; int j; int st; int no; int ov; int x; int y; int hl; int r; int e;
    int oo[64]; int on[64];
    d = 0; k = 0;
    while (k < cxf_nt) {
        if (cxf_tp(k, '{')) {
            e = cxf_e1tail(k - 1);
            if (d == 0 && e < 0 && cxf_mt[k] > k) {
                cxm_start(u, cxf_ln[k]); cxm_m("unisa safe: cannot name the function before this body for the owns check"); return cxm_fail();
            }
            if (d == 0 && cxf_tp(e, ')') && cxf_mt[e] > 0 && cxf_tid(cxf_mt[e] - 1) && cxf_mt[k] > k) {
                nm = cxf_mt[e] - 1; rb = cxf_mt[k];
                st = 0; b = nm - 1;
                while (b >= 0 && !cxf_tp(b, ';') && !cxf_tp(b, '}') && !cxf_tp(b, '{')) { if (cxf_tis(b, "static")) st = 1; b = b - 1; }
                r = 0; while (r < cxm_nown) { if (cxm_eqn(cxm_src + cxf_o[nm], cxf_n[nm], cxm_own[r])) st = 1; r = r + 1; }
                if (cxf_isuns(nm)) st = 1;
                no = 0; ov = 0; hl = 0;
                j = k + 1;
                while (!st && j < rb) {
                    if (cxf_tid(j) && cxf_tp(j + 1, '=') && !cxf_tp(j + 2, '=') && !cxf_tp(j - 1, '.') && !cxf_tp(j - 1, '>') && !cxf_e1deref(j)
                        && cxf_isalloc(cxf_skcast(j + 2))) {
                        y = 0; x = 0; while (x < no) { if (on[x] == cxf_n[j] && cxf_e1same(oo[x], cxf_o[j], on[x])) y = 1; x = x + 1; }
                        if (!y) { if (no >= 64) ov = 1; else { oo[no] = cxf_o[j]; on[no] = cxf_n[j]; no = no + 1; } }
                    }
                    j = j + 1;
                }
                if (ov) { cxm_start(u, cxf_ln[nm]); cxm_m("unisa safe: more than 64 owned names for the owns check in "); cxm_mn(cxm_src + cxf_o[nm], cxf_n[nm]); return cxm_fail(); }
                j = k + 1;
                while (!st && j < rb && !hl) {
                    if (cxf_tis(j, "return")) {
                        x = cxf_skcast(j + 1);
                        if (cxf_tp(x, '(') && cxf_tid(x + 1) && cxf_mt[x] == x + 2 && cxf_tp(x + 3, ';')) x = x + 1;
                        if (cxf_isalloc(x)) hl = cxf_ln[j];
                        else if (cxf_tid(x) && (cxf_tp(x + 1, ';') || (cxf_tp(x + 1, ')') && cxf_tp(x + 2, ';')))) {
                            y = 0; while (y < no) { if (on[y] == cxf_n[x] && cxf_e1same(oo[y], cxf_o[x], on[y])) hl = cxf_ln[j]; y = y + 1; }
                        }
                    }
                    j = j + 1;
                }
                if (hl) {
                    cxm_start(u, hl); cxm_m("function "); cxm_mn(cxm_src + cxf_o[nm], cxf_n[nm]);
                    cxm_m(" returns an owned block; declare it with #pragma unisa owns "); cxm_mn(cxm_src + cxf_o[nm], cxf_n[nm]);
                    return cxm_fail();
                }
                k = rb + 1; continue;
            }
            d = d + 1;
        } else if (cxf_tp(k, '}') && d > 0) d = d - 1;
        k = k + 1;
    }
    return 0;
}
/* the safe unit u: every unsafe NAME is a function of the unit, then each other function body is walked */
static int cxf_unit(int u) {
    int k; int d; int round; int nm; int rb; int s; int j; int ok;
    if (cxf_lex()) { cxm_start(u, 1); cxm_m("unisa safe: too large or unbalanced for the flow check in unit"); return cxm_fail(); }
    cxf_nnr = 0; round = 0;
    while (round < 3) {
        d = 0; k = 0;
        while (k < cxf_nt) {
            if (cxf_tp(k, '{')) {
                if (d == 0 && cxf_tp(k - 1, ')') && cxf_mt[k - 1] > 0 && cxf_tid(cxf_mt[k - 1] - 1) && cxf_mt[k] > k) {
                    nm = cxf_mt[k - 1] - 1; rb = cxf_mt[k]; s = cxf_last(k, rb);
                    if (s >= 0 && cxf_tid(s) && cxf_tp(s + 1, '(') && cxf_noret(s) && !cxf_locnr(nm) && cxf_nnr < CXF_NR) {
                        cxf_nro[cxf_nnr] = cxf_o[nm]; cxf_nrn[cxf_nnr] = cxf_n[nm]; cxf_nnr = cxf_nnr + 1;
                    }
                    k = rb + 1; continue;
                }
                d = d + 1;
            } else if (cxf_tp(k, '}') && d > 0) d = d - 1;
            k = k + 1;
        }
        round = round + 1;
    }
    j = 0;
    while (j < cxm_nuns) {
        ok = 0; d = 0; k = 0;
        while (k < cxf_nt && !ok) {
            if (cxf_tp(k, '{') && d == 0 && cxf_tp(k - 1, ')') && cxf_mt[k - 1] > 0 && cxf_tid(cxf_mt[k - 1] - 1) && cxf_mt[k] > k) {
                if (cxm_eqn(cxm_src + cxf_o[cxf_mt[k - 1] - 1], cxf_n[cxf_mt[k - 1] - 1], cxm_uns[j])) ok = 1;
                k = cxf_mt[k] + 1; continue;
            }
            if (cxf_tp(k, '{')) d = d + 1; else if (cxf_tp(k, '}') && d > 0) d = d - 1;
            k = k + 1;
        }
        if (!ok) { cxm_start(u, cxm_unsl[j]); cxm_m("unisa unsafe "); cxm_m(cxm_uns[j]); cxm_m(": no function "); cxm_m(cxm_uns[j]); cxm_m(" in this unit"); return cxm_fail(); }
        j = j + 1;
    }
    cxf_hit = 0; cxf_over = 0; d = 0; k = 0;
    while (k < cxf_nt && !cxf_hit) {
        if (cxf_tp(k, '{')) {
            if (d == 0 && cxf_tp(k - 1, ')') && cxf_mt[k - 1] > 0 && cxf_tid(cxf_mt[k - 1] - 1) && cxf_mt[k] > k) {
                nm = cxf_mt[k - 1] - 1; rb = cxf_mt[k];
                cxf_fo = cxf_o[nm]; cxf_fn = cxf_n[nm];
                if (!cxf_isuns(nm)) cxf_body(k, rb);
                if (cxf_over == 1 && !cxf_hit) { cxm_start(u, cxf_ln[nm]); cxm_m("unisa safe: "); cxm_mn(cxm_src + cxf_fo, cxf_fn); cxm_m(" is too deep for the flow check"); return cxm_fail(); }
                if (cxf_over && !cxf_hit) {
                    cxm_start(u, cxf_ln[nm]); cxm_m("unisa safe: ");
                    if (cxf_over == 2) cxm_m("more than 64 released names");
                    else if (cxf_over == 3) cxm_m("more than 32 goto labels");
                    else if (cxf_over == 4) cxm_m("loops or switches nested deeper than 64");
                    else if (cxf_over == 5) cxm_m("goto labels not stable after 64 walks");
                    else cxm_m("more than 256 shadowing declarations");
                    cxm_m(" for the flow check in "); cxm_mn(cxm_src + cxf_fo, cxf_fn);
                    return cxm_fail();
                }
                k = rb + 1; continue;
            }
            d = d + 1;
        } else if (cxf_tp(k, '}') && d > 0) d = d - 1;
        k = k + 1;
    }
    if (!cxf_hit) return cxf_e1(u);
    cxm_start(u, cxf_hl);
    if (cxf_hit == 2) cxm_m("unisa safe: double free of "); else cxm_m("unisa safe: use after free of ");
    cxm_mn(cxm_src + cxf_vo[cxf_hv], cxf_vl[cxf_hv]); cxm_m(" in "); cxm_mn(cxm_src + cxf_fo, cxf_fn);
    return cxm_fail();
}
/* the directive at s[i] ('#' at the start of a line), ending at the first newline not after a splice.  mode 0 handles
   `#pragma unisa`; every mode reads `#pragma unisa export` (the list belongs to the scan), tracks #if nesting
   (*cond) and records #define names.  The line is blanked after. */
int cxm_directive(int u, int mode, int i, int line, int *cond, int seen, int *endp) {
    char *s; int e; int a; int b; int wb; int we; int k;
    s = cxm_src; e = i;
    while (e < cxm_nsrc) {
        long nl = cxm_i_ch(s + e, '\n', (long)(cxm_nsrc - e));
        if (nl < 0) { e = cxm_nsrc; break; }
        e = e + (int)nl;
        if (e == 0 || (s[e - 1] != 1 && s[e - 1] != '\\')) break;
        e = e + 1;
    }
    *endp = e;
    b = cxm_id(s, i + 1, e, &a);
    if (cxm_eqn(s + a, b - a, "if") || cxm_eqn(s + a, b - a, "ifdef") || cxm_eqn(s + a, b - a, "ifndef")) *cond = *cond + 1;
    if (cxm_eqn(s + a, b - a, "endif") && *cond > 0) *cond = *cond - 1;
    if (mode == 1 && cxm_eqn(s + a, b - a, "include")) cxm_hasinc_u[u] = 1;
    if (cxm_eqn(s + a, b - a, "define")) {
        we = cxm_id(s, b, e, &wb);
        if (we > wb) cxm_addmac(s, wb, we - wb);
        if (mode == 0) cxf_define(s, b, e);
    }
    if (cxm_eqn(s + a, b - a, "pragma")) {
        we = cxm_id(s, b, e, &wb);
        int legacy = cxm_eqn(s + wb, we - wb, "unisa");
        int vendor = (legacy || cxm_eqn(s + wb, we - wb, "cx")) && (we >= e || (s[we] & 255) <= 32);
        /* Plan mode scans each unit before its export pass. Interface mode only scans exports. */
        if (legacy && vendor && (mode == 0 || !cxm_on)) {
            if (cxm_strict_r1) { cxm_start(u, line); cxm_m("CXM-E107 legacy unisa pragma"); return cxm_fail(); }
            {
                int lb2 = 0; int le2 = cxm_word(s, we, e, &lb2);
                if (le2 > lb2 && cxm_eqn(s + lb2, le2 - lb2, "module")) {
                    int mb2 = 0; int me2 = cxm_word(s, le2, e, &mb2);
                    int mk2 = mb2;
                    while (mk2 < me2) { if (s[mk2] == '.') { cxm_start(u, line); cxm_m("CXM-E107 legacy unisa pragma"); return cxm_fail(); } mk2 = mk2 + 1; }
                }
            }
            cxm_warn_old(u, line);
        }
        if (vendor && mode != 0) {
            b = cxm_word(s, we, e, &a);
            if (cxm_eqn(s + a, b - a, "module")) cxm_modseen = 1;
            if (cxm_eqn(s + a, b - a, "export") || cxm_eqn(s + a, b - a, "pub") || cxm_eqn(s + a, b - a, "pub_pkg") || cxm_eqn(s + a, b - a, "extern_c")) {
                if (seen) { cxm_start(u, line); cxm_m("CXM-E109 pragma after first declaration"); return cxm_fail(); }
                if (*cond > 0) { cxm_start(u, line); cxm_m("CXM-E109 pragma inside conditional"); return cxm_fail(); }
                we = cxm_word(s, b, e, &wb);
                if (cxm_eqn(s + a, b - a, "pub") && we > wb && cxm_eqn(s + wb, we - wb, "use")) {
                    /* pub use PATH handled in mode 0 */
                } else {
                    int prev_nexp1 = cxm_nexp;
                    if (cxm_exportline(u, line, b, e)) return 1;
                    if (cxm_eqn(s + a, b - a, "pub") || cxm_eqn(s + a, b - a, "pub_pkg")) {
                        int ek1 = prev_nexp1;
                        while (ek1 < cxm_nexp) { cxm_exp_is_pub[ek1] = 1; ek1 = ek1 + 1; }
                    }
                }
            }
        }
        if (vendor && mode == 0) {
            b = cxm_word(s, we, e, &a);
            int is_unsafe_reg = 0;
            if (cxm_eqn(s + a, b - a, "unsafe")) {
                int ub = 0; int ue = cxm_word(s, b, e, &ub);
                if (ue > ub && (cxm_eqn(s + ub, ue - ub, "begin") || cxm_eqn(s + ub, ue - ub, "end"))) is_unsafe_reg = 1;
            }
            if (seen && !is_unsafe_reg) { cxm_start(u, line); cxm_m("unisa pragma after first declaration"); return cxm_fail(); }
            if (*cond > 0) { cxm_start(u, line); cxm_m("unisa pragma inside conditional"); return cxm_fail(); }
            if (cxm_eqn(s + a, b - a, "use") || cxm_eqn(s + a, b - a, "module")) {
                we = cxm_word(s, b, e, &wb);
                if (we == wb) { cxm_start(u, line); cxm_m("unisa "); cxm_mn(s + a, b - a); cxm_m(" takes a module name"); return cxm_fail(); }
                if (s[a] == 'u') {
                    /* NAME [::sym [as alias]] | NAME (item [as alias], ...) */
                    char *w = s + wb; int wn = we - wb; int nl = wn; int sb = 0; int sl = 0; int ab = 0; int al = 0; int q;
                    int has_parens = 0;
                    k = 0; while (k < wn && w[k] != ':' && w[k] != '(') k = k + 1;
                    if (k < wn && w[k] == '(') {
                        nl = k;
                        q = wb + k;
                        has_parens = 1;
                    } else if (k < wn && w[k + 1] == ':') {
                        nl = k;
                        sb = k + 2; k = k + 2; sl = 0;
                        while (k < wn && cxm_idch(w[k] & 255)) { sl = sl + 1; k = k + 1; }
                        if (sl == 0 || k < wn) { cxm_start(u, line); cxm_m("bad symbol name \""); cxm_mn(w + sb, wn - sb); cxm_m("\""); return cxm_fail(); }
                        q = cxm_word(s, we, e, &i);
                        if (q > i && cxm_eqn(s + i, q - i, "as")) {
                            q = cxm_word(s, q, e, &ab);
                            if (q > ab) { al = q - ab; }
                        }
                    } else {
                        q = we;
                        while (q < e && (s[q] & 255) <= 32) q = q + 1;
                        if (q < e && s[q] == '(') has_parens = 1;
                    }
                    if (has_parens) {
                        q = q + 1; /* skip '(' */
                        while (q < e) {
                            while (q < e && ((s[q] & 255) <= 32 || s[q] == ',')) q = q + 1;
                            if (q >= e || s[q] == ')') break;
                            int ib = q;
                            while (q < e && cxm_idch(s[q] & 255)) q = q + 1;
                            int il = q - ib;
                            if (il == 0) break;
                            int alb = 0; int all = 0;
                            int q2 = q;
                            while (q2 < e && (s[q2] & 255) <= 32) q2 = q2 + 1;
                            if (q2 + 2 < e && s[q2] == 'a' && s[q2 + 1] == 's' && (s[q2 + 2] & 255) <= 32) {
                                q2 = q2 + 2;
                                while (q2 < e && (s[q2] & 255) <= 32) q2 = q2 + 1;
                                alb = q2;
                                while (q2 < e && cxm_idch(s[q2] & 255)) q2 = q2 + 1;
                                all = q2 - alb;
                                q = q2;
                            }
                            if (cxm_adduse(u, w, nl, line, s + ib, il, (all ? s + alb : 0), all)) return 1;
                        }
                    } else {
                        if (cxm_adduse(u, w, nl, line, w + sb, sl, (al ? s + ab : 0), al)) return 1;
                    }
                }
                else {
                    /* Accept module PATH [prefix NAME]: match full path, last dot segment, or explicit prefix against file stem */
                    int mtail = wb;
                    int mk = wb;
                    int pb = 0; int pe = 0; int pwb = 0; int pwe = 0;
                    while (mk < we) { if (s[mk] == '.') mtail = mk + 1; mk = mk + 1; }
                    pe = cxm_word(s, we, e, &pb);
                    if (pe > pb && cxm_eqn(s + pb, pe - pb, "prefix")) {
                        pwe = cxm_word(s, pe, e, &pwb);
                    }
                    if (legacy && !cxm_eqn(s + wb, we - wb, cxm_stem[u]) && !cxm_eqn(s + mtail, we - mtail, cxm_stem[u]) &&
                        !(pwe > pwb && cxm_eqn(s + pwb, pwe - pwb, cxm_stem[u]))) {
                        cxm_start(u, line); cxm_m("module "); cxm_mn(s + wb, we - wb); cxm_m(" is not the file stem "); cxm_m(cxm_stem[u]); return cxm_fail();
                    }
                    cxm_cpyn(cxm_name[u], s + wb, we - wb, CXM_NAMEW);
                    if (pwe > pwb) cxm_cpyn(cxm_mprefix[u], s + pwb, pwe - pwb, CXM_SYMW);
                    else cxm_cpyn(cxm_mprefix[u], s + mtail, we - mtail, CXM_SYMW);
                    if (!legacy) {
                        int pk = 0;
                        while (pk < cxm_n) {
                            if (pk != u && cxm_mprefix[pk][0] && cxm_eq(cxm_mprefix[pk], cxm_mprefix[u]) &&
                                !cxm_eq(cxm_name[pk], cxm_name[u])) {
                                cxm_start(u, line); cxm_m("CXM-E111 duplicate module prefix "); cxm_m(cxm_mprefix[u]); return cxm_fail();
                            }
                            pk = pk + 1;
                        }
                    }
                    cxm_modseen = 1;
                }
            } else if (cxm_eqn(s + a, b - a, "export") || cxm_eqn(s + a, b - a, "pub") || cxm_eqn(s + a, b - a, "pub_pkg") || cxm_eqn(s + a, b - a, "extern_c")) {
                if ((cxm_strict_r1 || (!legacy && cxm_modseen)) && cxm_eqn(s + a, b - a, "export")) { cxm_start(u, line); cxm_m("CXM-E107 legacy export pragma"); return cxm_fail(); }
                we = cxm_word(s, b, e, &wb);
                if (cxm_eqn(s + a, b - a, "extern_c") && we > wb) {
                    int ek = 0;
                    while (ek < cxm_nextc) {
                        if (cxm_extc_u[ek] != u && cxm_eqn(s + wb, we - wb, cxm_extc[ek])) {
                            cxm_start(u, line); cxm_m("CXM-E111 duplicate extern_c "); cxm_mn(s + wb, we - wb); return cxm_fail();
                        }
                        ek = ek + 1;
                    }
                    if (cxm_nextc < 64) {
                        cxm_cpyn(cxm_extc[cxm_nextc], s + wb, we - wb, CXM_SYMW);
                        cxm_extc_u[cxm_nextc] = u;
                        cxm_nextc = cxm_nextc + 1;
                    }
                }
                if (cxm_eqn(s + a, b - a, "pub") && we > wb && cxm_eqn(s + wb, we - wb, "use")) {
                    we = cxm_word(s, we, e, &wb);
                    if (we > wb) {
                        if (cxm_adduse(u, s + wb, we - wb, line, 0, 0, 0, 0)) return 1;
                        if (cxm_nuse[u] > 0) cxm_use_pub[u][cxm_nuse[u] - 1] = 1;
                    }
                } else {
                    int prev_nexp = cxm_nexp;
                    if (cxm_exportline(u, line, b, e)) return 1;
                    if (cxm_eqn(s + a, b - a, "pub") || cxm_eqn(s + a, b - a, "pub_pkg")) {
                        int ek2 = prev_nexp;
                        while (ek2 < cxm_nexp) {
                            cxm_exp_is_pub[ek2] = 1;
                            if (cxm_eqn(s + a, b - a, "pub_pkg") && cxm_npkgsym < 64) {
                                cxm_cpy(cxm_pkg_sym[cxm_npkgsym], cxm_exp[ek2], CXM_SYMW);
                                cxm_pkg_owner[cxm_npkgsym] = u;
                                cxm_npkgsym = cxm_npkgsym + 1;
                            }
                            ek2 = ek2 + 1;
                        }
                    }
                }
            } else if (cxm_eqn(s + a, b - a, "owns") || cxm_eqn(s + a, b - a, "gives")) {
                we = cxm_word(s, b, e, &wb);
                if (we == wb) { cxm_start(u, line); cxm_m("unisa owns takes a function name"); return cxm_fail(); }
                while (we > wb) {
                    k = wb; while (k < we && cxm_idch(s[k] & 255)) k = k + 1;
                    if (k < we || we - wb >= CXM_SYMW || cxm_nown >= CXM_MAXEXP) { cxm_start(u, line); cxm_m("unisa owns takes a function name"); return cxm_fail(); }
                    cxm_cpyn(cxm_own[cxm_nown], s + wb, we - wb, CXM_SYMW); cxm_ownl[cxm_nown] = line; cxm_nown = cxm_nown + 1;
                    we = cxm_word(s, we, e, &wb);
                }
            } else if (cxm_eqn(s + a, b - a, "safe")) {
                we = cxm_word(s, b, e, &wb);
                if (we > wb) { cxm_start(u, line); cxm_m("unisa safe takes no operand"); return cxm_fail(); }
                cxm_safe = line;
            } else if (cxm_eqn(s + a, b - a, "unsafe")) {
                we = cxm_word(s, b, e, &wb);
                if (we == wb) { cxm_start(u, line); cxm_m("unisa unsafe takes a function name"); return cxm_fail(); }
                while (we > wb) {
                    k = wb; while (k < we && cxm_idch(s[k] & 255)) k = k + 1;
                    if (k < we || we - wb >= CXM_SYMW || cxm_nuns >= CXM_MAXEXP) { cxm_start(u, line); cxm_m("unisa unsafe takes a function name"); return cxm_fail(); }
                    cxm_cpyn(cxm_uns[cxm_nuns], s + wb, we - wb, CXM_SYMW); cxm_unsl[cxm_nuns] = line; cxm_nuns = cxm_nuns + 1;
                    we = cxm_word(s, we, e, &wb);
                }
            } else if (cxm_eqn(s + a, b - a, "move_only") || cxm_eqn(s + a, b - a, "takes") || cxm_eqn(s + a, b - a, "keeps") || cxm_eqn(s + a, b - a, "borrow")) {
                /* Reserved memory-safety pragmas: parsed & accepted, no semantics in v0.2.21 */
            } else if (cxm_eqn(s + a, b - a, "dock")) {
                /* `#pragma unisa dock` (bare) or `#pragma unisa dock include|libc`: a
                   declaration only -- it records which boundary the unit is allowed to
                   touch and produces no code. Per plans/cx-dock-pragma.md a unit that is
                   NOT a module (no `#pragma unisa module`, nobody `use`s it) needs no
                   dock, so this never becomes mandatory by itself. */
                we = cxm_word(s, b, e, &wb);
                if (we > wb && !(cxm_eqn(s + wb, we - wb, "include") || cxm_eqn(s + wb, we - wb, "libc"))) {
                    cxm_start(u, line); cxm_m("unisa dock takes nothing or include|libc"); return cxm_fail();
                }
            } else { cxm_start(u, line); cxm_m("unknown unisa pragma "); cxm_mn(s + a, b - a); return cxm_fail(); }
        }
    }
    k = i; while (k < e) { if (s[k] != '\n') s[k] = ' '; k = k + 1; }
    return 0;
}
/* every owns NAME of the scanned unit is a non-static function defined in it (prd_cx.md 11.7, the second message) */
int cxm_ownschk(int u) {
    int j; int k; int nb; int nl; int isfn; int ok;
    j = 0;
    while (j < cxm_nown) {
        ok = 0; k = 0;
        while (k < cxm_nitem && !ok) {
            if (cxm_ibody[k] >= 0 && cxm_dname(cxm_src, cxm_ib[k], cxm_ibody[k], &nb, &nl, &isfn) && isfn
                && cxm_eqn(cxm_src + nb, nl, cxm_own[j]) && !cxm_haskw(cxm_src, cxm_ib[k], cxm_ibody[k], "static")) ok = 1;
            k = k + 1;
        }
        if (!ok) { cxm_start(u, cxm_ownl[j]); cxm_m("unisa owns "); cxm_m(cxm_own[j]); cxm_m(": no non-static function "); cxm_m(cxm_own[j]); cxm_m(" in this unit"); return cxm_fail(); }
        j = j + 1;
    }
    return 0;
}
/* scan the loaded unit: directives (mode 0: the unisa pragmas), then the file-scope items (cxm_ib..) */
int cxm_scan(int u, int mode) {
    char *s; int n; int i; int line; int bol; int depth; int cond; int seen; int ib; int iline; int icond; int body; int eq; int last; int q; int e;
    s = cxm_src; n = cxm_nsrc; i = 0; line = 1; bol = 1; depth = 0; cond = 0; seen = 0;
    ib = 0 - 1; iline = 0; icond = 0; body = 0 - 1; eq = 0; last = 0;
    cxm_nitem = 0; cxm_macreset(); cxm_nexp = 0; cxm_modseen = 0; cxm_nown = 0; cxm_safe = 0; cxm_nuns = 0; cxf_nrel = 0;
    if (mode == 0) { int ek0 = 0; while (ek0 < CXM_MAXEXP) { cxm_exp_is_pub[ek0] = 0; ek0 = ek0 + 1; } }
    if (cxm_flen[u] == 0 && n > 0) {
        unsigned long long fh0 = 1469598103934665603ULL;
        int bi0 = 0;
        while (bi0 < n) { fh0 = (fh0 ^ (unsigned long long)(unsigned char)s[bi0]) * 1099511628211ULL; bi0 = bi0 + 1; }
        cxm_fhash[u] = fh0;
        cxm_flen[u] = n;
    }
    if (mode == 0) {
        int line_pos = 0;
        int p_hs = -1, p_sl = -1, p_dq = -1, p_sq = -1;
        while (i < n && seen == 0) {
            while (i < n && s[i] != '\n' && (cxm_cht[(unsigned char)s[i]] & 2)) i = i + 1;
            if (i >= n) break;
            if (s[i] == '\n') { line = line + 1; i = i + 1; line_pos = i; continue; }
            if (s[i] == '/' && i + 1 < n && s[i + 1] == '/') {
                long nl = cxm_i_ch(s + i, '\n', (long)(n - i));
                if (nl < 0) { i = n; break; }
                i = i + (int)nl + 1;
                line = line + 1; line_pos = i;
                continue;
            }
            if (s[i] == '/' && i + 1 < n && s[i + 1] == '*') {
                i = i + 2;
                while (i < n && !(s[i] == '*' && i + 1 < n && s[i + 1] == '/')) {
                    if (s[i] == '\n') line = line + 1;
                    i = i + 1;
                }
                if (i + 1 < n) i = i + 2;
                line_pos = i;
                continue;
            }
            if (s[i] == '#') {
                if (cxm_directive(u, mode, i, line, &cond, seen, &e)) return 1;
                { int k = i; while (k < e) { long nl = cxm_i_ch(s + k, '\n', (long)(e - k)); if (nl < 0) break; line = line + 1; k = k + (int)nl + 1; } }
                i = e; line_pos = i;
                if (cxm_safe || cxm_nown > 0) {
                    cxm_strip_from(0);
                    bol = 0;
                    break;
                }
                continue;
            }
            seen = 1;
            line_pos = i;
        }
        /* R1 E110: verify #pragma cx pub / pub_pkg symbols are non-static functions or types */
        {
            int ek = 0;
            while (ek < cxm_nexp) {
                if (cxm_exp_is_pub[ek]) {
                    char *enm = cxm_exp[ek];
                    int elen = cxm_len(enm);
                    int found_ok = 0;
                    int found_static = 0;
                    int p = 0;
                    while (p + elen <= n) {
                        if (s[p] == enm[0] && (p == 0 || !cxm_idch(s[p - 1] & 255)) &&
                            (p + elen == n || !cxm_idch(s[p + elen] & 255)) && cxm_eqn(s + p, elen, enm)) {
                            int q2 = p + elen;
                            while (q2 < n && (s[q2] == ' ' || s[q2] == '\t' || s[q2] == '\n' || s[q2] == '\r')) q2 = q2 + 1;
                            if (q2 < n && s[q2] == '(') {
                                int lb = p;
                                while (lb > 0 && s[lb - 1] != '\n') lb = lb - 1;
                                int sp = lb;
                                while (sp < p && (s[sp] == ' ' || s[sp] == '\t')) sp = sp + 1;
                                if (sp + 6 <= p && cxm_eqn(s + sp, 6, "static") && (s[sp + 6] == ' ' || s[sp + 6] == '\t')) {
                                    found_static = 1;
                                } else {
                                    found_ok = 1;
                                }
                            } else {
                                int lb = p;
                                while (lb > 0 && s[lb - 1] != '\n') lb = lb - 1;
                                int sp = lb;
                                while (sp < p && (s[sp] == ' ' || s[sp] == '\t')) sp = sp + 1;
                                if ((sp + 6 <= p && cxm_eqn(s + sp, 6, "struct")) ||
                                    (sp + 4 <= p && cxm_eqn(s + sp, 4, "enum")) ||
                                    (sp + 7 <= p && cxm_eqn(s + sp, 7, "typedef")) ||
                                    (sp + 7 <= p && s[sp] == '#' && cxm_eqn(s + sp + 1, 6, "define")) ||
                                    (q2 < n && (s[q2] == ')' || s[q2] == ','))) {
                                    found_ok = 1;
                                }
                            }
                        }
                        p = p + 1;
                    }
                    if (found_static && !found_ok) { cxm_start(u, 1); cxm_m("CXM-E110 pub symbol is static: "); cxm_m(enm); return cxm_fail(); }
                    if (!found_ok) { cxm_start(u, 1); cxm_m("CXM-E110 pub symbol not a function or type: "); cxm_m(enm); return cxm_fail(); }
                    if (cxm_mprefix[u][0]) {
                        int pl = cxm_len(cxm_mprefix[u]);
                        if (!(elen > pl && cxm_eqn(enm, pl, cxm_mprefix[u]) && enm[pl] == '_') && !cxm_eq(enm, cxm_mprefix[u])) {
                            cxm_start(u, 1); cxm_m("CXM-E110 pub symbol missing module prefix: "); cxm_m(enm); return cxm_fail();
                        }
                    }
                }
                ek = ek + 1;
            }
        }
        /* R1 E101 forged extern, E101 pub_pkg cross-package, E101 opaque struct, E104 unused use, E107 unbound legacy, E108 bound name in macro body */
        if (cxm_mprefix[u][0] && cxm_nuse[u] == 0) {
            int sp3 = i;
            while (sp3 + 8 <= n) {
                if (s[sp3] == 's' && (sp3 == 0 || !cxm_idch(s[sp3 - 1] & 255)) && cxm_eqn(s + sp3, 7, "sy_read") && s[sp3 + 7] == '(') {
                    cxm_start(u, 1); cxm_m("CXM-E107 unbound legacy global sy_read"); return cxm_fail();
                }
                sp3 = sp3 + 1;
            }
        }
        if (cxm_mprefix[u][0] && cxm_nuse[u] > 0) {
            /* E104 unused use check */
            int uk0 = 0;
            while (uk0 < cxm_nuse[u]) {
                char *bn = cxm_ualias[u][uk0][0] ? cxm_ualias[u][uk0] : (cxm_usym[u][uk0][0] ? cxm_usym[u][uk0] : 0);
                int used = 0;
                if (bn) {
                    int bnl = cxm_len(bn);
                    int sp4 = i;
                    while (sp4 + bnl <= n) {
                        if (s[sp4] == bn[0] && (sp4 == 0 || !cxm_idch(s[sp4 - 1] & 255)) &&
                            (sp4 + bnl == n || !cxm_idch(s[sp4 + bnl] & 255)) && cxm_eqn(s + sp4, bnl, bn)) { used = 1; break; }
                        sp4 = sp4 + 1;
                    }
                } else {
                    int vu = cxm_use[u][uk0];
                    char *vp = cxm_mprefix[vu];
                    int vpl = cxm_len(vp);
                    int sp4 = i;
                    if (vpl == 0) used = 1;
                    while (!used && sp4 + vpl + 1 < n) {
                        if (s[sp4] == vp[0] && (sp4 == 0 || !cxm_idch(s[sp4 - 1] & 255)) && cxm_eqn(s + sp4, vpl, vp) && s[sp4 + vpl] == '_') { used = 1; break; }
                        sp4 = sp4 + 1;
                    }
                    if (!used && cxm_use_pub[u][uk0]) used = 1;
                    if (!used) {
                        int pk3 = 0;
                        while (pk3 < cxm_nuse[vu]) {
                            if (cxm_use_pub[vu][pk3]) { used = 1; break; }
                            pk3 = pk3 + 1;
                        }
                    }
                }
                if (!used) { cxm_start(u, 1); cxm_m("CXM-E104 unused use"); return cxm_fail(); }
                uk0 = uk0 + 1;
            }
            /* E101 opaque struct field access (only when struct <name> has an imported module prefix and no local definition) */
            {
                int sp5 = i;
                while (sp5 + 2 < n) {
                    if (s[sp5] == '-' && s[sp5 + 1] == '>') {
                        int sp6 = i;
                        int hit_opaque = 0;
                        while (sp6 + 7 < sp5 && !hit_opaque) {
                            if (s[sp6] == 's' && (sp6 == 0 || !cxm_idch(s[sp6 - 1] & 255)) && cxm_eqn(s + sp6, 6, "struct") && (s[sp6 + 6] == ' ' || s[sp6 + 6] == '\t')) {
                                int snb = sp6 + 7;
                                while (snb < sp5 && (s[snb] == ' ' || s[snb] == '\t')) snb = snb + 1;
                                int sne = snb;
                                while (sne < sp5 && cxm_idch(s[sne] & 255)) sne = sne + 1;
                                int snl = sne - snb;
                                if (snl > 0) {
                                    int uk1 = 0;
                                    while (uk1 < cxm_nuse[u] && !hit_opaque) {
                                        int vu1 = cxm_use[u][uk1];
                                        char *vp1 = cxm_mprefix[vu1];
                                        int vpl1 = cxm_len(vp1);
                                        if (vpl1 > 0 && snl > vpl1 && cxm_eqn(s + snb, vpl1, vp1) && s[snb + vpl1] == '_') {
                                            /* Confirm no local definition 'struct <name> {' in this unit */
                                            int ld = i;
                                            int is_local = 0;
                                            while (ld + 7 + snl < n) {
                                                if (s[ld] == 's' && cxm_eqn(s + ld, 6, "struct") && (s[ld + 6] == ' ' || s[ld + 6] == '\t')) {
                                                    int lb2 = ld + 7;
                                                    while (lb2 < n && (s[lb2] == ' ' || s[lb2] == '\t')) lb2 = lb2 + 1;
                                                    if (lb2 + snl < n && cxm_eqsn(s + lb2, s + snb, snl) && !cxm_idch(s[lb2 + snl] & 255)) {
                                                        int lb3 = lb2 + snl;
                                                        while (lb3 < n && (s[lb3] == ' ' || s[lb3] == '\t' || s[lb3] == '\n')) lb3 = lb3 + 1;
                                                        if (lb3 < n && s[lb3] == '{') { is_local = 1; break; }
                                                    }
                                                }
                                                ld = ld + 1;
                                            }
                                            if (!is_local) hit_opaque = 1;
                                        }
                                        uk1 = uk1 + 1;
                                    }
                                }
                            }
                            sp6 = sp6 + 1;
                        }
                        if (hit_opaque) { cxm_start(u, 1); cxm_m("CXM-E101 opaque struct field access"); return cxm_fail(); }
                    }
                    sp5 = sp5 + 1;
                }
            }
            int p = 0;
            while (p < n) {
                int lb = p;
                while (p < n && s[p] != '\n') p = p + 1;
                int le = p;
                if (p < n && s[p] == '\n') p = p + 1;
                int sp = lb;
                while (sp < le && (s[sp] == ' ' || s[sp] == '\t')) sp = sp + 1;
                if (sp + 7 <= le && cxm_eqn(s + sp, 6, "extern") && (s[sp + 6] == ' ' || s[sp + 6] == '\t')) {
                    cxm_start(u, 1); cxm_m("CXM-E101 forged extern declaration"); return cxm_fail();
                }
                if (sp + 7 <= le && s[sp] == '#' && cxm_eqn(s + sp + 1, 6, "define")) {
                    int body_p = sp + 7;
                    while (body_p < le && (s[body_p] == ' ' || s[body_p] == '\t')) body_p = body_p + 1;
                    while (body_p < le && cxm_idch(s[body_p] & 255)) body_p = body_p + 1;
                    if (body_p < le && s[body_p] == '(') { while (body_p < le && s[body_p] != ')') body_p = body_p + 1; if (body_p < le) body_p = body_p + 1; }
                    int uk = 0;
                    while (uk < cxm_nuse[u]) {
                        char *bn = cxm_ualias[u][uk][0] ? cxm_ualias[u][uk] : (cxm_usym[u][uk][0] ? cxm_usym[u][uk] : 0);
                        int bnl = bn ? cxm_len(bn) : 0;
                        int mp = body_p;
                        while (bn && bnl > 0 && mp + bnl <= le) {
                            if (s[mp] == bn[0] && !cxm_idch(s[mp - 1] & 255) &&
                                (mp + bnl == le || !cxm_idch(s[mp + bnl] & 255)) && cxm_eqn(s + mp, bnl, bn)) {
                                cxm_start(u, 1); cxm_m("CXM-E108 bound name in macro body: "); cxm_m(bn); return cxm_fail();
                            }
                            mp = mp + 1;
                        }
                        if (!bn) {
                            int vu = cxm_use[u][uk];
                            char *vp = cxm_mprefix[vu];
                            int vpl = cxm_len(vp);
                            int mp2 = body_p;
                            while (vpl > 0 && mp2 + vpl + 1 < le) {
                                if (s[mp2] == vp[0] && !cxm_idch(s[mp2 - 1] & 255) && cxm_eqn(s + mp2, vpl, vp) && s[mp2 + vpl] == '_') {
                                    cxm_start(u, 1); cxm_m("CXM-E108 bound module symbol in macro body"); return cxm_fail();
                                }
                                mp2 = mp2 + 1;
                            }
                        }
                        uk = uk + 1;
                    }
                }
            }
            /* E101 pub_pkg cross-package check */
            int pk2 = 0;
            while (pk2 < cxm_npkgsym) {
                int ow = cxm_pkg_owner[pk2];
                if (ow != u) {
                    int d1 = 0; while (cxm_name[u][d1] && cxm_name[u][d1] != '.') d1 = d1 + 1;
                    int d2 = 0; while (cxm_name[ow][d2] && cxm_name[ow][d2] != '.') d2 = d2 + 1;
                    int same_pkg = (d1 == d2);
                    if (same_pkg) { int dk = 0; while (dk < d1) { if (cxm_name[u][dk] != cxm_name[ow][dk]) { same_pkg = 0; break; } dk = dk + 1; } }
                    if (!same_pkg) {
                        char *ps = cxm_pkg_sym[pk2];
                        int psl = cxm_len(ps);
                        int sp2 = i;
                        while (psl > 0 && sp2 + psl <= n) {
                            if (s[sp2] == ps[0] && (sp2 == 0 || !cxm_idch(s[sp2 - 1] & 255)) &&
                                (sp2 + psl == n || !cxm_idch(s[sp2 + psl] & 255)) && cxm_eqn(s + sp2, psl, ps)) {
                                cxm_start(u, 1); cxm_m("CXM-E101 pub_pkg symbol used outside package: "); cxm_m(ps); return cxm_fail();
                            }
                            sp2 = sp2 + 1;
                        }
                    }
                }
                pk2 = pk2 + 1;
            }
        }
        if (seen == 1 && !(cxm_safe || cxm_nown > 0)) {
            while (i < n) {
                if (p_hs < i) { long r = cxm_i_ch(s + i, '#', (long)(n - i)); p_hs = (r >= 0) ? (i + (int)r) : n; }
                if (p_hs >= n) break;
                if (p_sl < i) { long r = cxm_i_ch(s + i, '/', (long)(n - i)); p_sl = (r >= 0) ? (i + (int)r) : n; }
                if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(n - i)); p_dq = (r >= 0) ? (i + (int)r) : n; }
                if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(n - i)); p_sq = (r >= 0) ? (i + (int)r) : n; }
                i = p_hs;
                if (p_sl < i) i = p_sl;
                if (p_dq < i) i = p_dq;
                if (p_sq < i) i = p_sq;
                if (i >= n) break;
                if (s[i] == '#') {
                    int q2 = i - 1;
                    while (q2 >= 0 && (s[q2] == ' ' || s[q2] == '\t')) q2 = q2 - 1;
                    if (q2 < 0 || s[q2] == '\n') {
                        int k2 = i + 1;
                        while (k2 < n && (s[k2] == ' ' || s[k2] == '\t')) k2 = k2 + 1;
                        if (!(k2 + 6 <= n && s[k2] == 'p' && s[k2 + 1] == 'r' && s[k2 + 2] == 'a'
                              && s[k2 + 3] == 'g' && s[k2 + 4] == 'm' && s[k2 + 5] == 'a'
                              && (k2 + 6 == n || !(cxm_cht[(unsigned char)s[k2 + 6]] & 1)))) {
                            int e2 = k2;
                            while (e2 < n) {
                                long nl = cxm_i_ch(s + e2, '\n', (long)(n - e2));
                                if (nl < 0) { e2 = n; break; }
                                e2 = e2 + (int)nl;
                                if (e2 == 0 || (s[e2 - 1] != 1 && s[e2 - 1] != '\\')) break;
                                e2 = e2 + 1;
                            }
                            i = e2;
                            continue;
                        }
                        while (line_pos < i) {
                            long nl = cxm_i_ch(s + line_pos, '\n', (long)(i - line_pos));
                            if (nl < 0) { line_pos = i; break; }
                            line = line + 1;
                            line_pos = line_pos + (int)nl + 1;
                        }
                        if (cxm_directive(u, mode, i, line, &cond, seen, &e)) return 1;
                        { int k = i; while (k < e) { long nl = cxm_i_ch(s + k, '\n', (long)(e - k)); if (nl < 0) break; line = line + 1; k = k + (int)nl + 1; } }
                        i = e; line_pos = i;
                        if (cxm_safe || cxm_nown > 0) {
                            cxm_strip_from(0);
                            bol = 0;
                            break;
                        }
                        continue;
                    }
                    i = i + 1;
                    continue;
                }
                if (s[i] == '/' && i + 1 < n && s[i + 1] == '/') {
                    long nl = cxm_i_ch(s + i, '\n', (long)(n - i));
                    i = (nl >= 0) ? (i + (int)nl + 1) : n;
                    continue;
                }
                if (s[i] == '/' && i + 1 < n && s[i + 1] == '*') {
                    i = i + 2;
                    while (i < n) {
                        long st = cxm_i_ch(s + i, '*', (long)(n - i));
                        if (st < 0) { i = n; break; }
                        i = i + (int)st;
                        if (i + 1 < n && s[i + 1] == '/') { i = i + 2; break; }
                        i = i + 1;
                    }
                    continue;
                }
                if (s[i] == '"' || s[i] == 39) {
                    q = s[i]; i = i + 1;
                    while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\' && i + 1 < n) i = i + 1; i = i + 1; }
                    if (i < n && s[i] == q) i = i + 1;
                    continue;
                }
                i = i + 1;
            }
        }
    }
    while (i < n) {
        if (depth > 0) {
            if (body >= 0) {
                /* fast path inside function body: track only {, }, ", ', and # */
                int p_lb = -1, p_rb = -1, p_dq = -1, p_sq = -1, p_hs = -1;
                int body_start = i;
                while (i < n && depth > 0) {
                    unsigned char c;
                    if (p_lb < i) { long r = cxm_i_ch(s + i, '{', (long)(n - i)); p_lb = (r >= 0) ? (i + (int)r) : n; }
                    if (p_rb < i) { long r = cxm_i_ch(s + i, '}', (long)(n - i)); p_rb = (r >= 0) ? (i + (int)r) : n; }
                    if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(n - i)); p_dq = (r >= 0) ? (i + (int)r) : n; }
                    if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(n - i)); p_sq = (r >= 0) ? (i + (int)r) : n; }
                    if (p_hs < i) { long r = cxm_i_ch(s + i, '#', (long)(n - i)); p_hs = (r >= 0) ? (i + (int)r) : n; }
                    i = p_lb;
                    if (p_rb < i) i = p_rb;
                    if (p_dq < i) i = p_dq;
                    if (p_sq < i) i = p_sq;
                    if (p_hs < i) i = p_hs;
                    if (i >= n) break;
                    c = (unsigned char)s[i];
                    if (c == '#') {
                        int q2 = i - 1;
                        while (q2 >= 0 && (s[q2] == ' ' || s[q2] == '\t')) q2 = q2 - 1;
                        if (q2 < 0 || s[q2] == '\n') {
                            while (body_start < i) {
                                long nl = cxm_i_ch(s + body_start, '\n', (long)(i - body_start));
                                if (nl < 0) { body_start = i; break; }
                                line = line + 1;
                                body_start = body_start + (int)nl + 1;
                            }
                            if (cxm_directive(u, mode, i, line, &cond, seen, &e)) return 1;
                            if (cond > 0) icond = 1;
                            i = e;
                            continue;
                        }
                        i = i + 1;
                        continue;
                    }
                    if (c == '"' || c == 39) {
                        q = c; i = i + 1;
                        while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\') i = i + 1; i = i + 1; }
                        if (i < n && s[i] == q) i = i + 1;
                        continue;
                    }
                    if (c == '{') { depth = depth + 1; i = i + 1; continue; }
                    if (c == '}') {
                        depth = depth - 1;
                        if (depth == 0) {
                            while (body_start < i) {
                                long nl = cxm_i_ch(s + body_start, '\n', (long)(i - body_start));
                                if (nl < 0) { body_start = i; break; }
                                line = line + 1;
                                body_start = body_start + (int)nl + 1;
                            }
                            if (cxm_nitem >= CXM_ITEMS) { cxm_start(u, line); cxm_m("too many file-scope items for the module scan"); return cxm_fail(); }
                            cxm_ib[cxm_nitem] = ib; cxm_ie[cxm_nitem] = i + 1; cxm_ibody[cxm_nitem] = body; cxm_iline[cxm_nitem] = iline;
                            cxm_icond[cxm_nitem] = icond; cxm_nitem = cxm_nitem + 1; ib = 0 - 1;
                            last = '}'; bol = 0; i = i + 1; break;
                        }
                        i = i + 1;
                        continue;
                    }
                    i = i + 1;
                }
                if (depth > 0) {
                    while (body_start < i) {
                        long nl = cxm_i_ch(s + body_start, '\n', (long)(i - body_start));
                        if (nl < 0) break;
                        line = line + 1;
                        body_start = body_start + (int)nl + 1;
                    }
                }
                continue;
            }
            {
                int p_lb = -1, p_rb = -1, p_lp = -1, p_rp = -1, p_lk = -1, p_rk = -1, p_dq = -1, p_sq = -1, p_hs = -1;
                int span_start = i;
                while (i < n && depth > 0) {
                    unsigned char c;
                    if (p_lb < i) { long r = cxm_i_ch(s + i, '{', (long)(n - i)); p_lb = (r >= 0) ? (i + (int)r) : n; }
                    if (p_rb < i) { long r = cxm_i_ch(s + i, '}', (long)(n - i)); p_rb = (r >= 0) ? (i + (int)r) : n; }
                    if (p_lp < i) { long r = cxm_i_ch(s + i, '(', (long)(n - i)); p_lp = (r >= 0) ? (i + (int)r) : n; }
                    if (p_rp < i) { long r = cxm_i_ch(s + i, ')', (long)(n - i)); p_rp = (r >= 0) ? (i + (int)r) : n; }
                    if (p_lk < i) { long r = cxm_i_ch(s + i, '[', (long)(n - i)); p_lk = (r >= 0) ? (i + (int)r) : n; }
                    if (p_rk < i) { long r = cxm_i_ch(s + i, ']', (long)(n - i)); p_rk = (r >= 0) ? (i + (int)r) : n; }
                    if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(n - i)); p_dq = (r >= 0) ? (i + (int)r) : n; }
                    if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(n - i)); p_sq = (r >= 0) ? (i + (int)r) : n; }
                    if (p_hs < i) { long r = cxm_i_ch(s + i, '#', (long)(n - i)); p_hs = (r >= 0) ? (i + (int)r) : n; }
                    i = p_lb;
                    if (p_rb < i) i = p_rb;
                    if (p_lp < i) i = p_lp;
                    if (p_rp < i) i = p_rp;
                    if (p_lk < i) i = p_lk;
                    if (p_rk < i) i = p_rk;
                    if (p_dq < i) i = p_dq;
                    if (p_sq < i) i = p_sq;
                    if (p_hs < i) i = p_hs;
                    if (i >= n) break;
                    c = (unsigned char)s[i];
                    if (c == '#') {
                        int q2 = i - 1;
                        while (q2 >= 0 && (s[q2] == ' ' || s[q2] == '\t')) q2 = q2 - 1;
                        if (q2 < 0 || s[q2] == '\n') {
                            while (span_start < i) {
                                long nl = cxm_i_ch(s + span_start, '\n', (long)(i - span_start));
                                if (nl < 0) { span_start = i; break; }
                                line = line + 1;
                                span_start = span_start + (int)nl + 1;
                            }
                            if (cxm_directive(u, mode, i, line, &cond, seen, &e)) return 1;
                            if (cond > 0) icond = 1;
                            i = e;
                            continue;
                        }
                        i = i + 1;
                        continue;
                    }
                    if (c == '"' || c == 39) {
                        q = c; i = i + 1;
                        while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\') i = i + 1; i = i + 1; }
                        if (i < n && s[i] == q) i = i + 1;
                        continue;
                    }
                    if (c == '{' || c == '(' || c == '[') { depth = depth + 1; i = i + 1; continue; }
                    if (c == '}' || c == ')' || c == ']') {
                        depth = depth - 1;
                        last = c; i = i + 1;
                        if (depth == 0) { bol = 0; break; }
                        continue;
                    }
                    i = i + 1;
                }
                while (span_start < i) {
                    long nl = cxm_i_ch(s + span_start, '\n', (long)(i - span_start));
                    if (nl < 0) break;
                    line = line + 1;
                    span_start = span_start + (int)nl + 1;
                }
            }
            continue;
        }
        if (s[i] == '\n') { line = line + 1; bol = 1; i = i + 1; continue; }
        if (cxm_cht[(unsigned char)s[i]] & 2) { i = i + 1; continue; }
        if (bol && s[i] == '#') {
            if (cxm_directive(u, mode, i, line, &cond, seen, &e)) return 1;
            i = e; continue;
        }
        bol = 0; seen = 1;
        if (ib < 0) { ib = i; iline = line; icond = cond > 0; body = 0 - 1; eq = 0; }
        if (cond > 0) icond = 1;
        if (s[i] == '"' || s[i] == 39) {
            q = s[i]; i = i + 1;
            while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\') i = i + 1; i = i + 1; }
            if (i < n && s[i] == q) i = i + 1;
            last = q; continue;
        }
        if (cxm_cht[(unsigned char)s[i]] & 1) { while (i < n && (cxm_cht[(unsigned char)s[i]] & 1)) i = i + 1; last = 'a'; continue; }
        if (s[i] == '(' || s[i] == '[') depth = depth + 1;
        if (s[i] == ')' || s[i] == ']') { if (depth > 0) depth = depth - 1; }
        if (s[i] == '=' && depth == 0) eq = 1;
        if (s[i] == '{') { if (depth == 0 && eq == 0 && last == ')' && body < 0) body = i; depth = depth + 1; }
        if (s[i] == '}') {
            if (depth > 0) depth = depth - 1;
            if (depth == 0 && body >= 0) {
                if (cxm_nitem >= CXM_ITEMS) { cxm_start(u, line); cxm_m("too many file-scope items for the module scan"); return cxm_fail(); }
                cxm_ib[cxm_nitem] = ib; cxm_ie[cxm_nitem] = i + 1; cxm_ibody[cxm_nitem] = body; cxm_iline[cxm_nitem] = iline;
                cxm_icond[cxm_nitem] = icond; cxm_nitem = cxm_nitem + 1; ib = 0 - 1; i = i + 1; last = '}'; continue;
            }
        }
        if (s[i] == ';' && depth == 0) {
            if (cxm_nitem >= CXM_ITEMS) { cxm_start(u, line); cxm_m("too many file-scope items for the module scan"); return cxm_fail(); }
            cxm_ib[cxm_nitem] = ib; cxm_ie[cxm_nitem] = i + 1; cxm_ibody[cxm_nitem] = 0 - 1; cxm_iline[cxm_nitem] = iline;
            cxm_icond[cxm_nitem] = icond; cxm_nitem = cxm_nitem + 1; ib = 0 - 1;
        }
        last = s[i]; i = i + 1;
    }
    if (mode != 2) {
        if (cxm_nown > 0 && cxm_ownschk(u)) return 1;
        if (cxm_safe) return cxf_unit(u);
    }
    return 0;
}

int cxm_hv(char *s) { int h = 0; while (*s) { h = (h * 31 + (*s & 255)) & 65535; s = s + 1; } return h & 511; }
static void cxm_symreset(void) { cxm_nsym = 0; cxm_rn = 0; cxm_i_st(cxm_hd, 0, (long)sizeof(cxm_hd)); }
int cxm_addsym(char *t, int l, int u, int line, int kind, int b, int e) {
    int h;
    if (cxm_nsym >= CXM_SYMS) { cxm_start(u, line); cxm_m("too many names for the module check"); return cxm_fail(); }
    cxm_cpyn(cxm_sym[cxm_nsym], t, l, CXM_SYMW);
    cxm_symu[cxm_nsym] = u; cxm_syml[cxm_nsym] = line; cxm_symk[cxm_nsym] = kind; cxm_symb[cxm_nsym] = b; cxm_syme[cxm_nsym] = e;
    h = cxm_hv(cxm_sym[cxm_nsym]); cxm_hn[cxm_nsym] = cxm_hd[h]; cxm_hd[h] = cxm_nsym + 1;
    cxm_nsym = cxm_nsym + 1;
    return 0;
}
int cxm_ismac(char *t, int l) {
    int h; int i; int k;
    if (cxm_nmac == 0 || l <= 0) return 0;
    h = 0; k = 0; while (k < l) { h = (h * 31 + (t[k] & 255)) & 65535; k = k + 1; }
    i = cxm_mhd[h & 255];
    while (i) { i = i - 1; if (cxm_eqn(t, l, cxm_mac[i])) return 1; i = cxm_mhn[i]; }
    return 0;
}
int cxm_reserved(char *t, int l) {
    if (l >= 3 && t[0] == 'c' && t[1] == 'x' && t[2] == '_') return 3;
    if (l >= 4 && t[0] == '_' && t[1] == 'c' && t[2] == 'x' && t[3] == '_') return 4;
    if (l >= 4 && t[0] == '_' && t[1] == '_' && t[2] == 'u' && t[3] == '_') return 4;
    return 0;
}
/* the export checks of one exported item s[b..e) named nm: #if, module macros, reserved prefix */
int cxm_exportok(int u, int k, int b, int e, char *nm, int nl) {
    char *s; int i; int r;
    s = cxm_src;
    if (cxm_icond[k] && !cxm_mprefix[u][0]) {
        cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_mn(nm, nl);
        cxm_m(" under #if (conditional interface)"); return cxm_fail();
    }
    if (cxm_nmac > 0 && b < e) {
        unsigned char *cht = cxm_cht;
        i = b;
        while (i < e) {
            unsigned char c = (unsigned char)s[i];
            if (cht[c] & 1) {
                int tb = i, tl;
                i = i + 1;
                while (i < e && (cht[(unsigned char)s[i]] & 1)) i = i + 1;
                tl = i - tb;
                if (c < '0' || c > '9') {
                    if (cxm_mac_c0[c] && tl >= cxm_mac_minl && tl <= cxm_mac_maxl && cxm_ismac(s + tb, tl)) {
                        cxm_start(u, cxm_iline[k]); cxm_m("exported "); cxm_mn(nm, nl); cxm_m(" uses macro "); cxm_mn(s + tb, tl);
                        cxm_m("; make it an enum constant"); return cxm_fail();
                    }
                }
                continue;
            }
            if (c == '"' || c == 39) {
                int q = c; i = i + 1;
                while (i < e && s[i] != q) { if (s[i] == '\\') i = i + 1; i = i + 1; }
                if (i < e) i = i + 1;
                continue;
            }
            i = i + 1;
        }
    }
    r = cxm_reserved(nm, nl);
    if (r) {
        cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_mn(nm, nl);
        cxm_m("; the "); cxm_mn(nm, r); cxm_m(" prefix is reserved for the prelude"); return cxm_fail();
    }
    return 0;
}
/* append s[b..e) to cxm_ift with blanks collapsed (string and character constants as they are) */
int cxm_emit(int b, int e) {
    char *s; int i; int sp; int q;
    int p_sp = -1, p_nl = -1, p_tb = -1, p_cr = -1, p_dq = -1, p_sq = -1;
    s = cxm_src; i = b; sp = 0;
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    while (i < e) {
        if ((s[i] & 255) <= 32) {
            sp = 1; i = i + 1;
            while (i < e && (s[i] & 255) <= 32) i = i + 1;
            continue;
        }
        if (cxm_nift >= CXM_IFMAX - 2) return 1;
        if (sp) { cxm_ift[cxm_nift] = ' '; cxm_nift = cxm_nift + 1; sp = 0; }
        if (s[i] == '"' || s[i] == 39) {
            int qb = i, ql;
            q = s[i]; i = i + 1;
            while (i < e && s[i] != q) { if (s[i] == '\\' && i + 1 < e) i = i + 1; i = i + 1; }
            if (i < e) i = i + 1;
            ql = i - qb;
            if (cxm_nift + ql >= CXM_IFMAX - 1) return 1;
            cxm_i_cp(cxm_ift + cxm_nift, s + qb, (long)ql);
            cxm_nift = cxm_nift + ql;
            continue;
        }
        {
            int m, run_len;
            if (p_sp < i) { long r = cxm_i_ch(s + i, ' ', (long)(e - i)); p_sp = (r >= 0) ? (i + (int)r) : e; }
            if (p_nl < i) { long r = cxm_i_ch(s + i, '\n', (long)(e - i)); p_nl = (r >= 0) ? (i + (int)r) : e; }
            if (p_tb < i) { long r = cxm_i_ch(s + i, '\t', (long)(e - i)); p_tb = (r >= 0) ? (i + (int)r) : e; }
            if (p_cr < i) { long r = cxm_i_ch(s + i, '\r', (long)(e - i)); p_cr = (r >= 0) ? (i + (int)r) : e; }
            if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(e - i)); p_dq = (r >= 0) ? (i + (int)r) : e; }
            if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(e - i)); p_sq = (r >= 0) ? (i + (int)r) : e; }
            m = p_sp;
            if (p_nl < m) m = p_nl;
            if (p_tb < m) m = p_tb;
            if (p_cr < m) m = p_cr;
            if (p_dq < m) m = p_dq;
            if (p_sq < m) m = p_sq;
            run_len = m - i;
            if (run_len <= 0) {
                cxm_ift[cxm_nift] = s[i]; cxm_nift = cxm_nift + 1; i = i + 1;
            } else {
                if (cxm_nift + run_len >= CXM_IFMAX - 1) return 1;
                cxm_i_cp(cxm_ift + cxm_nift, s + i, (long)run_len);
                cxm_nift = cxm_nift + run_len;
                i = m;
            }
        }
    }
    return 0;
}
/* the names a type item defines: its typedef name, "struct T" for a tag with a body, its enum constants */
int cxm_typenames(int u, int k, int b, int e, int istypedef, int tb, int te) {
    char *s; int i; int j; int nb; int nl; int isfn; char key[CXM_SYMW]; int kl; int d; int prev;
    s = cxm_src; i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        if (cxm_is(s, "struct") || cxm_is(s, "union") || cxm_is(s, "enum")) {
            kl = cxm_cpyn(key, s + cxm_tokb, cxm_tokl, CXM_SYMW - 2);
            j = cxm_tok(s, i, e);
            if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) {
                int tb2; int tl2; tb2 = cxm_tokb; tl2 = cxm_tokl;
                cxm_tok(s, j, e);
                if (cxm_tokl == 1 && s[cxm_tokb] == '{') {
                    key[kl] = ' '; cxm_cpyn(key + kl + 1, s + tb2, tl2, CXM_SYMW - kl - 1);
                    if (cxm_exportok(u, k, b, b, key + kl + 1, tl2)) return 1;
                    if (cxm_addsym(key, cxm_len(key), u, cxm_iline[k], 1, tb, te)) return 1;
                }
            }
            if (key[0] == 'e') {           /* enum constants: identifiers at the start of the body or after a ',' */
                while (i < e) { i = cxm_tok(s, i, e); if (cxm_tokl == 0 || (cxm_tokl == 1 && s[cxm_tokb] == '{')) break; }
                d = 1; prev = 1;
                while (i < e && d > 0) {
                    i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
                    if (cxm_tokl == 1 && (s[cxm_tokb] == '{' || s[cxm_tokb] == '(' || s[cxm_tokb] == '[')) d = d + 1;
                    if (cxm_tokl == 1 && (s[cxm_tokb] == '}' || s[cxm_tokb] == ')' || s[cxm_tokb] == ']')) d = d - 1;
                    if (d == 1 && prev && cxm_idch(s[cxm_tokb] & 255)) {
                        if (cxm_exportok(u, k, b, b, s + cxm_tokb, cxm_tokl)) return 1;
                        if (cxm_addsym(s + cxm_tokb, cxm_tokl, u, cxm_iline[k], 1, tb, te)) return 1;
                    }
                    prev = d == 1 && cxm_tokl == 1 && s[cxm_tokb] == ',';
                }
            }
            break;
        }
        if (cxm_is(s, "typedef") || cxm_is(s, "const") || cxm_is(s, "volatile")) continue;
        break;
    }
    if (istypedef && cxm_dname(s, b, e, &nb, &nl, &isfn)) {
        if (cxm_exportok(u, k, b, b, s + nb, nl)) return 1;
        if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 1, tb, te)) return 1;
    }
    return 0;
}
/* 1 if nm is on the public list of the cxpack.tsv row for this file.  0 if that row exists and omits nm.
   2 if there is no manifest, or no row whose path is this file. */
int cxm_listed(int u, char *nm, int nl) {
    char man[CXM_PATHW]; char rel[CXM_PATHW];
    static char pack[65536];
    static char pack_man[CXM_PATHW];
    static int pack_n = -99;
    static int pack_u_hit = 0;
    static int pack_u_pb = 0;
    static int pack_u_pe = 0;
    int dl; int k; int n; int i; int hit;
    char *s;
    if (cxm_pack_u == u && pack_n != -99) {
        if (pack_n == -1) return 2;
        if (!pack_u_hit) return 2;
        s = pack;
        {
            int p = pack_u_pb, end = pack_u_pe;
            while (p < end) {
                int b = p, e;
                while (p < end && s[p] != ',') p = p + 1;
                e = p;
                while (b < e && s[b] == ' ') b = b + 1;
                while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\r')) e = e - 1;
                if (e - b == nl) {
                    int q2 = 0;
                    while (q2 < nl && s[b + q2] == nm[q2]) q2 = q2 + 1;
                    if (q2 == nl) return 1;
                }
                if (p < end && s[p] == ',') p = p + 1;
            }
        }
        return 0;
    }
    dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    if (dl + 12 >= CXM_PATHW) { cxm_start(u, 1); cxm_m("cxpack.tsv path too long"); cxm_fail(); return -1; }
    k = 0; while (k < dl) { man[k] = cxm_path[u][k]; k = k + 1; }
    if (cxm_cpy(man + dl, "cxpack.tsv", CXM_PATHW - dl) < 10) return 2;
    if (pack_n != -99 && cxm_eq(man, pack_man)) {
        n = pack_n;
    } else {
        n = cxm_rd(man, pack, 65535);
        cxm_cpy(pack_man, man, CXM_PATHW);
        pack_n = n;
        if (n >= 0) pack[n] = 0;
    }
    if (n == -1) { cxm_pack_u = u; pack_u_hit = 0; return 2; }
    if (n < 0) { cxm_start(u, 1); cxm_m(n == -2 ? "cxpack.tsv too large" : "cannot read cxpack.tsv"); cxm_fail(); return -1; }
    k = 0;
    {
        int plen = cxm_len(cxm_path[u]);
        while (dl + k < plen && k < CXM_PATHW - 1) { rel[k] = cxm_path[u][dl + k]; k = k + 1; }
    }
    rel[k] = 0;
    {
        int rl = k;
        s = pack; i = 0; hit = 0;
        cxm_pack_u = u; pack_u_hit = 0; pack_u_pb = 0; pack_u_pe = 0;
        while (i < n) {
            int line; int t1; int t2;
            line = i;
            {
                long nlo = cxm_i_ch(s + i, '\n', (long)(n - i));
                i = (nlo >= 0) ? (i + (int)nlo) : n;
            }
            if (line < i && s[line] != '#') {
                t1 = line; while (t1 < i && s[t1] != '\t') t1 = t1 + 1;
                t2 = t1 + 1; while (t2 < i && s[t2] != '\t') t2 = t2 + 1;
                if (t1 < i && t2 < i && t2 - (t1 + 1) == rl) {
                    int q = 0;
                    while (q < rl && s[t1 + 1 + q] == rel[q]) q = q + 1;
                    if (q == rl) {
                        int p = t2 + 1, end = i;
                        if (end > p && s[end - 1] == '\r') end = end - 1;
                        hit = 1; pack_u_hit = 1; pack_u_pb = p; pack_u_pe = end;
                        while (p < end) {
                            int b = p, e;
                            while (p < end && s[p] != ',') p = p + 1;
                            e = p;
                            while (b < e && s[b] == ' ') b = b + 1;
                            while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\r')) e = e - 1;
                            if (e - b == nl) {
                                int q2 = 0;
                                while (q2 < nl && s[b + q2] == nm[q2]) q2 = q2 + 1;
                                if (q2 == nl) return 1;
                            }
                            if (p < end && s[p] == ',') p = p + 1;
                        }
                        break;
                    }
                }
            }
            if (i < n && s[i] == '\n') i = i + 1;
        }
    }
    if (hit) return 0;
    return 2;
}
/* project the loaded unit u.  lib: a used module -- classify every item, refuse by name, and write its interface
   text into cxm_ift; otherwise only record its non-static function definitions (collision check) */
static unsigned char cxm_item_flags(char *s, int b, int e) {
    int i = b;
    unsigned char fl = 0;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        if (cxm_tokl == 1) {
            char c = s[cxm_tokb];
            if (c == '(' || c == '[' || c == '{') {
                char cl = (c == '(') ? ')' : ((c == '[') ? ']' : '}');
                int gd = 1;
                int p_op = -1, p_cl = -1, p_dq = -1, p_sq = -1;
                while (i < e && gd > 0) {
                    int m;
                    if (p_op < i) { long r = cxm_i_ch(s + i, c, (long)(e - i)); p_op = (r >= 0) ? (i + (int)r) : e; }
                    if (p_cl < i) { long r = cxm_i_ch(s + i, cl, (long)(e - i)); p_cl = (r >= 0) ? (i + (int)r) : e; }
                    if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(e - i)); p_dq = (r >= 0) ? (i + (int)r) : e; }
                    if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(e - i)); p_sq = (r >= 0) ? (i + (int)r) : e; }
                    m = p_op;
                    if (p_cl < m) m = p_cl;
                    if (p_dq < m) m = p_dq;
                    if (p_sq < m) m = p_sq;
                    i = m;
                    if (i >= e) break;
                    if (s[i] == '"' || s[i] == 39) {
                        char q = s[i]; i = i + 1;
                        while (i < e && s[i] != q) { if (s[i] == '\\') i = i + 1; i = i + 1; }
                        if (i < e) i = i + 1;
                    } else if (s[i] == c) { gd = gd + 1; i = i + 1; }
                    else { gd = gd - 1; i = i + 1; }
                }
                continue;
            }
            if (c == '=') break;
        }
        if (cxm_tokl == 7 && cxm_eqn(s + cxm_tokb, 7, "typedef")) fl = fl | 1;
        else if (cxm_tokl == 6 && cxm_eqn(s + cxm_tokb, 6, "static")) fl = fl | 2;
        else if (cxm_tokl == 6 && cxm_eqn(s + cxm_tokb, 6, "extern")) fl = fl | 4;
    }
    return fl;
}
int cxm_get_dname_inner(char *s, int k, int *nb, int *nl, int *isfn) {
    if (cxm_ihasdn[k] < 0) {
        int e = cxm_ibody[k] >= 0 ? cxm_ibody[k] : cxm_ie[k];
        cxm_ihasdn[k] = (signed char)cxm_dname(s, cxm_ib[k], e, &cxm_inb[k], &cxm_inl[k], &cxm_iisfn[k]);
    }
    if (cxm_ihasdn[k]) {
        *nb = cxm_inb[k]; *nl = cxm_inl[k]; *isfn = cxm_iisfn[k];
        return 1;
    }
    return 0;
}
int cxm_project(int u, int lib) {
    char *s; int k; int b; int e; int nb; int nl; int isfn; int j; int found; int ntypes; int tb;
    s = cxm_src;
    k = 0;
    while (k < cxm_nitem) {                          /* 0 private or nothing, 1 exported type, 2 exported function */
        int he; unsigned char fl;
        b = cxm_ib[k]; e = cxm_ie[k]; cxm_ikind[k] = 0; cxm_ihasdn[k] = -1; cxm_iflags[k] = 0;
        cxm_tok(s, b, e);
        if (cxm_tokl == 0 || (cxm_tokl == 1 && s[cxm_tokb] == ';') || cxm_is(s, "_Static_assert")) { k = k + 1; continue; }
        if (cxm_tokl == 6 && cxm_eqn(s + cxm_tokb, 6, "static")) { cxm_iflags[k] = 2; cxm_ikind[k] = 0; k = k + 1; continue; }
        if (cxm_tokl == 7 && cxm_eqn(s + cxm_tokb, 7, "typedef")) { cxm_iflags[k] = 1; cxm_ikind[k] = 1; k = k + 1; continue; }
        he = cxm_ibody[k] >= 0 ? cxm_ibody[k] : e;
        fl = cxm_item_flags(s, b, he);
        cxm_iflags[k] = fl;
        if (fl & 1) cxm_ikind[k] = 1;
        else if (fl & 2) cxm_ikind[k] = 0;
        else if (cxm_ibody[k] >= 0) cxm_ikind[k] = 2;
        else if ((cxm_firstis(s, b, e, "struct") || cxm_firstis(s, b, e, "union") || cxm_firstis(s, b, e, "enum"))
                 && !cxm_get_dname_inner(s, k, &nb, &nl, &isfn)) cxm_ikind[k] = 1;
        else cxm_ikind[k] = 3;                       /* a declaration: checked below */
        k = k + 1;
    }
    if (!lib) {
        k = 0;
        while (k < cxm_nitem) {
            if (cxm_ikind[k] == 2 && cxm_get_dname_inner(s, k, &nb, &nl, &isfn))
                if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 2, 0, 0)) return 1;
            k = k + 1;
        }
        return 0;
    }
    j = 0;
    while (j < cxm_nexp) {                           /* every listed name is a non-static function this unit defines */
        int why; why = 6;
        k = 0;
        while (k < cxm_nitem && why != 0) {
            if (cxm_get_dname_inner(s, k, &nb, &nl, &isfn) && cxm_eqn(s + nb, nl, cxm_exp[j])) {
                if (cxm_ikind[k] == 2) why = 0;
                else if (cxm_ibody[k] >= 0) why = 7;
                else if (!isfn && why == 6) why = 8;
            }
            k = k + 1;
        }
        if (why != 0 && !(why == 6 && cxm_exp_is_pub[j])) {
            cxm_start(u, 1); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_m(cxm_exp[j]);
            cxm_m(why == 6 ? " but does not define it" : why == 7 ? "; it is static" : "; only functions are listed"); return cxm_fail();
        }
        j = j + 1;
    }
    k = 0;
    while (k < cxm_nitem) {
        b = cxm_ib[k]; e = cxm_ie[k];
        if (cxm_ikind[k] == 2) {
            if (!cxm_get_dname_inner(s, k, &nb, &nl, &isfn)) { cxm_ikind[k] = 0; k = k + 1; continue; }
            if (cxm_eqn(s + nb, nl, "main")) { cxm_start(0 - 1, 0); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" defines main (a used module is a library)"); return cxm_fail(); }
            if (cxm_exportok(u, k, b, cxm_ibody[k], s + nb, nl)) return 1;
        }
        if (cxm_ikind[k] == 3) {
            if (!cxm_get_dname_inner(s, k, &nb, &nl, &isfn)) { cxm_ikind[k] = 0; k = k + 1; continue; }
            if (isfn) {
                found = 0; j = 0;
                while (j < cxm_nitem && !found) {
                    int nb2; int nl2; int f2;
                    if (cxm_ibody[j] >= 0 && cxm_get_dname_inner(s, j, &nb2, &nl2, &f2) && nl2 == nl) {
                        int q; q = 0; while (q < nl && s[nb + q] == s[nb2 + q]) q = q + 1; if (q == nl) found = 1;
                    }
                    j = j + 1;
                }
                if (!found) {
                    cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" declares "); cxm_mn(s + nb, nl);
                    cxm_m(" but does not define it (a module exports its own definitions)"); return cxm_fail();
                }
            } else if (!(cxm_iflags[k] & 4)) {
                cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports object "); cxm_mn(s + nb, nl);
                cxm_m("; make it static and export a function"); return cxm_fail();
            }
            cxm_ikind[k] = 0;
        }
        k = k + 1;
    }
    cxm_tb[u] = cxm_nift; ntypes = 0;
    k = 0;
    while (k < cxm_nitem) {
        if (cxm_ikind[k] == 1) {
            int td; td = (cxm_iflags[k] & 1) ? 1 : 0;
            if (td && cxm_get_dname_inner(s, k, &nb, &nl, &isfn)) j = 0;
            else {                                   /* the tag, or the enum keyword of an anonymous enum */
                j = cxm_tok(s, cxm_ib[k], cxm_ie[k]);
                while (cxm_tokl > 0 && (cxm_is(s, "const") || cxm_is(s, "volatile") || cxm_is(s, "typedef"))) j = cxm_tok(s, j, cxm_ie[k]);
                nb = cxm_tokb; nl = cxm_tokl;
                cxm_tok(s, j, cxm_ie[k]); if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) { nb = cxm_tokb; nl = cxm_tokl; }
            }
            if (cxm_exportok(u, k, cxm_ib[k], cxm_ie[k], s + nb, nl)) return 1;
            tb = cxm_nift;
            if (cxm_emit(cxm_ib[k], cxm_ie[k])) { cxm_start(u, cxm_iline[k]); cxm_m("interface too large"); return cxm_fail(); }
            if (cxm_typenames(u, k, cxm_ib[k], cxm_ie[k], td, tb, cxm_nift)) return 1;
            cxm_ift[cxm_nift] = '\n'; cxm_nift = cxm_nift + 1; ntypes = ntypes + 1;
        }
        k = k + 1;
    }
    cxm_te[u] = cxm_nift; cxm_fb[u] = cxm_nift;
    k = 0;
    while (k < cxm_nitem) {
        if (cxm_ikind[k] == 2) {
            int pub; int fb;
            cxm_get_dname_inner(s, k, &nb, &nl, &isfn);
            pub = cxm_listed(u, s + nb, nl);
            if (pub < 0) return 1;
            if (cxm_nexp > 0) {                      /* the source list decides; a cxpack.tsv row must agree with it */
                int in; in = cxm_exported(s + nb, nl);
                if (pub != 2 && pub != in) {
                    cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" export list differs from cxpack.tsv: "); cxm_mn(s + nb, nl); return cxm_fail();
                }
                pub = in;
            }
            if (pub == 0) { if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 3, 0, 0)) return 1; k = k + 1; continue; }
            fb = cxm_nift;
            if (cxm_emit(cxm_ib[k], cxm_ibody[k]) || cxm_nift >= CXM_IFMAX - 2) { cxm_start(u, cxm_iline[k]); cxm_m("interface too large"); return cxm_fail(); }
            cxm_ift[cxm_nift] = ';'; cxm_ift[cxm_nift + 1] = '\n'; cxm_nift = cxm_nift + 2;
            if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 0, fb, cxm_nift)) return 1;
        }
        k = k + 1;
    }
    cxm_fe[u] = cxm_nift;
    return 0;
}
/* the CXIF text of module u into cxm_out: full (types, then prototypes) or the type part only.
   When SYM is non-empty, every prototype identifier equal to SYM is written as ALIAS (the
   symbol-level import rename: `use m::sym as alias`).  Types are never renamed. */
int cxm_text(int u, int full, char *sym, char *alias) {
    char g[CXM_NAMEW]; int k;
    cxm_nout = 0;
    k = cxm_cpy(g, cxm_stem[u], CXM_NAMEW);
    while (k > 0) { k = k - 1; if (!cxm_idch(g[k] & 255)) g[k] = '_'; }
    cxm_o("/* CXIF v0 module "); cxm_o(cxm_stem[u]); if (!full) cxm_o(" types");
    if (sym && sym[0]) { cxm_o(" "); cxm_o(sym); cxm_o(" as "); cxm_o(alias); }
    cxm_o(" src-sha256 "); cxm_o(cxm_sha[u]); cxm_o(" -- generated, do not edit */\n");
    cxm_o("#ifndef CXIF_"); cxm_o(g); cxm_o("_"); cxm_o(cxm_sha[u]);
    if (sym && sym[0]) { cxm_o("_"); cxm_o(sym); }
    cxm_o("\n");
    cxm_o("#define CXIF_"); cxm_o(g); cxm_o("_"); cxm_o(cxm_sha[u]);
    if (sym && sym[0]) { cxm_o("_"); cxm_o(sym); }
    cxm_o("\n");
    cxm_on2(cxm_ift + cxm_tb[u], cxm_te[u] - cxm_tb[u]);
    if (full) {
        if (sym && sym[0]) {
            k = 0;
            while (k < cxm_nsym) {
                if (cxm_symu[k] == u && cxm_symk[k] == 0 && cxm_eq(cxm_sym[k], sym))
                    cxm_on_rename(cxm_ift, cxm_symb[k], cxm_syme[k], sym, alias ? alias : "");
                k = k + 1;
            }
        } else {
            cxm_on2(cxm_ift + cxm_fb[u], cxm_fe[u] - cxm_fb[u]);
        }
    }
    cxm_o("#endif\n");
    return cxm_nout >= CXM_IFMAX;
}
int cxm_outsha(char *hex) {
    unisa_sha256_hex(cxm_out, (size_t)cxm_nout, hex);
    return 0;
}
/* finish a renamed-body path at out[p]: <sha16 of cxm_out>.cx, so the name follows the bytes
   (no fixed name shared between concurrent invocations) */
int cxm_bodyname(char *out, int p) {
    char hex[65]; int k;
    cxm_outsha(hex);
    k = 0; while (k < 16) { out[p] = hex[k]; p = p + 1; k = k + 1; }
    out[p] = '.'; out[p + 1] = 'c'; out[p + 2] = 'x'; out[p + 3] = 0;
    return 0;
}
/* write cxm_out to $TMPDIR/ua-cxif-<sha16>.h unless that file already holds these bytes */
int cxm_put(char *path) {
    char hex[65]; char *td; int p; int k; int n;
    cxm_outsha(hex);
    td = getenv("TMPDIR"); if (td == 0 || td[0] == 0) td = getenv("TEMP");   /* TEMP: Windows, as the forwarding unit */
    if (td == 0 || td[0] == 0) td = "/tmp";
    p = cxm_cpy(path, td, CXM_PATHW - 40);
    k = cxm_cpy(path + p, "/ua-cxif-", 12); p = p + k;
    k = 0; while (k < 16) { path[p] = hex[k]; p = p + 1; k = k + 1; }
    path[p] = '.'; path[p + 1] = 'h'; path[p + 2] = 0;
    n = cxm_rd(path, cxm_cmp, CXM_IFMAX);
    if (n == cxm_nout) {
        if (cxm_fn_eq) { if (cxm_fn_eq(cxm_cmp, cxm_out, (long)n) == 0) return 0; }
        else { k = 0; while (k < n && cxm_cmp[k] == cxm_out[k]) k = k + 1; if (k == n) return 0; }
    }
    if (cxm_wr(path, cxm_out, cxm_nout)) { cxm_start(0 - 1, 0); cxm_m("cannot write the interface "); cxm_m(path); return cxm_fail(); }
    return 0;
}
/* write a body-symbol-renamed copy of module v: "#define SYM ALIAS" then the original
   source, to a fresh temp file; returns the path in OUT (0 on failure).  The rename is a
   macro, so the function definition, its recursive calls and any static use of SYM all
   change symbol together. */
int cxm_rewrite(int v, char *sym, char *alias, char *out) {
    char *td; int n; int k; int p;
    n = cxm_rd(cxm_arg[v], cxm_cmp, CXM_IFMAX);
    if (n < 0) return 1;
    td = getenv("TMPDIR"); if (td == 0 || td[0] == 0) td = getenv("TEMP");   /* TEMP: Windows, as the forwarding unit */
    if (td == 0 || td[0] == 0) td = "/tmp";
    p = cxm_cpy(out, td, CXM_PATHW - 40);
    k = cxm_cpy(out + p, "/ua-bodysrc-", 12); p = p + k;
    cxm_nout = 0;
    if (sym && sym[0]) {
        if (alias && alias[0]) { cxm_o("#define "); cxm_o(sym); cxm_o(" "); cxm_o(alias); cxm_o("\n"); }
        /* every other exported function of v gets a per-symbol unique name, so the
           functions not imported by this symbol-level use do not clash at link time. */
        k = 0;
        while (k < cxm_nsym) {
            if (cxm_symu[k] == v && cxm_symk[k] == 0 && !cxm_eq(cxm_sym[k], sym)) {
                cxm_o("#define "); cxm_o(cxm_sym[k]); cxm_o(" ua_sym_"); cxm_od(k); cxm_o("\n");
            }
            k = k + 1;
        }
    }
    cxm_on2(cxm_cmp, n);
    cxm_bodyname(out, p);
    if (cxm_wr(out, cxm_out, cxm_nout)) return 1;
    return 0;
}
int cxm_rewrite_multi(int u, int v, char *out) {
    char *td; int n; int k; int p;
    n = cxm_rd(cxm_arg[v], cxm_cmp, CXM_IFMAX);
    if (n < 0) return 1;
    td = getenv("TMPDIR"); if (td == 0 || td[0] == 0) td = getenv("TEMP");
    if (td == 0 || td[0] == 0) td = "/tmp";
    p = cxm_cpy(out, td, CXM_PATHW - 40);
    k = cxm_cpy(out + p, "/ua-bodysrc-", 12); p = p + k;
    cxm_nout = 0;
    k = 0;
    while (k < cxm_nuse[u]) {
        if (cxm_use[u][k] == v && cxm_usym[u][k][0]) {
            if (cxm_ualias[u][k][0]) {
                cxm_o("#define "); cxm_o(cxm_usym[u][k]); cxm_o(" "); cxm_o(cxm_ualias[u][k]); cxm_o("\n");
            }
        }
        k = k + 1;
    }
    k = 0;
    while (k < cxm_nsym) {
        int imported = 0, z = 0;
        if (cxm_symu[k] == v && cxm_symk[k] == 0) {
            while (z < cxm_nuse[u]) {
                if (cxm_use[u][z] == v && cxm_usym[u][z][0] && cxm_eq(cxm_usym[u][z], cxm_sym[k])) { imported = 1; break; }
                z = z + 1;
            }
            if (!imported) { cxm_o("#define "); cxm_o(cxm_sym[k]); cxm_o(" ua_sym_"); cxm_od(k); cxm_o("\n"); }
        }
        k = k + 1;
    }
    cxm_on2(cxm_cmp, n);
    cxm_bodyname(out, p);
    if (cxm_wr(out, cxm_out, cxm_nout)) return 1;
    return 0;
}
int cxm_srcsha(int u) {
    char hex[65];
    unisa_sha256_hex(cxm_src, (size_t)cxm_nsrc, hex);
    cxm_cpyn(cxm_sha[u], hex, 16, 17);
    return 0;
}
/* depth-first over `use`: a back edge is a cycle (named), the post-order is the dependency order */
int cxm_dfs(int u) {
    int k; int v; int j;
    cxm_color[u] = 1; cxm_stk[cxm_nstk] = u; cxm_nstk = cxm_nstk + 1;
    k = 0;
    while (k < cxm_nuse[u]) {
        v = cxm_use[u][k];
        if (cxm_color[v] == 1) {
            cxm_start(0 - 1, 0); cxm_m("module cycle: ");
            j = 0; while (cxm_stk[j] != v) j = j + 1;
            while (j < cxm_nstk) { cxm_m(cxm_name[cxm_stk[j]]); cxm_m(" -> "); j = j + 1; }
            cxm_m(cxm_name[v]);
            return cxm_fail();
        }
        if (cxm_color[v] == 0) { if (cxm_dfs(v)) return 1; }
        k = k + 1;
    }
    cxm_nstk = cxm_nstk - 1; cxm_color[u] = 2;
    cxm_topo[cxm_ntopo] = u; cxm_ntopo = cxm_ntopo + 1;
    return 0;
}
int cxm_samebytes(int a, int b) {
    int n; int k;
    n = cxm_syme[a] - cxm_symb[a];
    if (n != cxm_syme[b] - cxm_symb[b]) return 0;
    k = 0; while (k < n && cxm_ift[cxm_symb[a] + k] == cxm_ift[cxm_symb[b] + k]) k = k + 1;
    return k == n;
}
/* 1 when unit w uses module v importing only SYM under an alias (so SYM is renamed away and does not clash) */
int cxm_aliased(int w, int v, char *sym) {
    int k;
    k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_use[w][k] == v && cxm_usym[w][k][0] && cxm_eq(cxm_usym[w][k], sym) && cxm_ualias[w][k][0]) return 1;
        k = k + 1;
    }
    return 0;
}
/* 1 when unit w imports symbol SYM of module v: w is v itself, or w directly uses
   v (full import, or a symbol-level import that names SYM), or w reaches v
   transitively (a transitive symbol-level filter is not tracked). */
int cxm_imports(int w, int v, char *sym) {
    int k;
    if (w == v) return 1;
    k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_use[w][k] == v) {
            if (!cxm_usym[w][k][0]) return 1;
            if (cxm_eq(cxm_usym[w][k], sym)) return 1;
            return 0;
        }
        k = k + 1;
    }
    return cxm_reach[w][v];
}
/* a symbol-level use must name a function its module exports (CX-U-2) */
int cxm_usechk(void) {
    int u; int k; int i; int v;
    u = 0;
    while (u < cxm_n) {
        k = 0;
        while (k < cxm_nuse[u]) {
            if (cxm_usym[u][k][0]) {
                v = cxm_use[u][k]; i = 0;
                while (i < cxm_nsym && !(cxm_symu[i] == v && cxm_symk[i] == 0 && cxm_eq(cxm_sym[i], cxm_usym[u][k]))) i = i + 1;
                if (i == cxm_nsym) {
                    cxm_start(u, cxm_uline[u][k]); cxm_m("module "); cxm_m(cxm_name[v]); cxm_m(" does not export "); cxm_m(cxm_usym[u][k]);
                    cxm_m(" (used by "); cxm_m(cxm_arg[u]); cxm_m(")"); return cxm_fail();
                }
            }
            k = k + 1;
        }
        u = u + 1;
    }
    return 0;
}
int cxm_collisions(void) {
    int a; int b; int w; int seen; int nb; int i;
    a = 0;
    while (a < cxm_nsym) {
        nb = 0; i = cxm_hd[cxm_hv(cxm_sym[a])];      /* the b > a with a's name, from the chain (highest index first), taken lowest first */
        while (i && i - 1 != a) { if (cxm_eq(cxm_sym[i - 1], cxm_sym[a])) { cxm_cb[nb] = i - 1; nb = nb + 1; } i = cxm_hn[i - 1]; }
        while (nb > 0) {
            nb = nb - 1; b = cxm_cb[nb];
            if (cxm_symu[a] != cxm_symu[b]) {
                if (cxm_symk[a] == 0 && cxm_symk[b] == 0) {
                    w = 0; seen = 0;
                    while (w < cxm_n && !seen) {
                        if (cxm_imports(w, cxm_symu[a], cxm_sym[a]) && cxm_imports(w, cxm_symu[b], cxm_sym[b])) {
                            if (!cxm_aliased(w, cxm_symu[a], cxm_sym[a]) && !cxm_aliased(w, cxm_symu[b], cxm_sym[b])) seen = 1;
                        }
                        w = w + 1;
                    }
                    if (!seen) continue;
                    cxm_start(0 - 1, 0); cxm_m(cxm_sym[a]); cxm_m(" exported by both ");
                    cxm_m(cxm_name[cxm_symu[a]]); cxm_m(" ("); cxm_m(cxm_arg[cxm_symu[a]]); cxm_m(":"); cxm_md(cxm_syml[a]); cxm_m(") and ");
                    cxm_m(cxm_name[cxm_symu[b]]); cxm_m(" ("); cxm_m(cxm_arg[cxm_symu[b]]); cxm_m(":"); cxm_md(cxm_syml[b]); cxm_m(")");
                    return cxm_fail();
                }
                if ((cxm_symk[a] == 0 && cxm_symk[b] == 2) || (cxm_symk[a] == 2 && cxm_symk[b] == 0)) {
                    int d; int x; d = cxm_symk[a] == 2 ? a : b; x = cxm_symk[a] == 2 ? b : a;
                    cxm_start(cxm_symu[d], cxm_syml[d]); cxm_m(cxm_sym[d]); cxm_m(" is exported by "); cxm_m(cxm_name[cxm_symu[x]]);
                    return cxm_fail();
                }
                if (cxm_symk[a] == 1 && cxm_symk[b] == 1) {
                    w = 0; seen = 0;
                    while (w < cxm_n && !seen) {
                        if ((w == cxm_symu[a] || cxm_reach[w][cxm_symu[a]]) && (w == cxm_symu[b] || cxm_reach[w][cxm_symu[b]])) seen = 1;
                        w = w + 1;
                    }
                    if (seen) {
                        cxm_start(0 - 1, 0); cxm_m("type "); cxm_m(cxm_sym[a]); cxm_m(" from "); cxm_m(cxm_name[cxm_symu[a]]); cxm_m(" and ");
                        cxm_m(cxm_name[cxm_symu[b]]); cxm_m(cxm_samebytes(a, b) ? " is defined twice" : " differ");
                        return cxm_fail();
                    }
                }
            }
        }
        a = a + 1;
    }
    return 0;
}
/* a word that opens a declaration (storage class or type specifier), not sizeof */
int cxm_declword(char *t, int l) {
    if (l < 3 || l > 13) return 0;
    switch (t[0]) {
    case 'a': return l == 4 && cxm_eqn(t, l, "auto");
    case 'c': return (l == 4 && cxm_eqn(t, l, "char")) || (l == 5 && cxm_eqn(t, l, "const"));
    case 'd': return l == 6 && cxm_eqn(t, l, "double");
    case 'e': return (l == 4 && cxm_eqn(t, l, "enum")) || (l == 6 && cxm_eqn(t, l, "extern"));
    case 'f': return l == 5 && cxm_eqn(t, l, "float");
    case 'i': return (l == 3 && cxm_eqn(t, l, "int")) || (l == 6 && cxm_eqn(t, l, "inline"));
    case 'l': return l == 4 && cxm_eqn(t, l, "long");
    case 'r': return l == 8 && (cxm_eqn(t, l, "register") || cxm_eqn(t, l, "restrict"));
    case 's':
        if (l == 5) return cxm_eqn(t, l, "short");
        if (l == 6) return cxm_eqn(t, l, "static") || cxm_eqn(t, l, "struct") || cxm_eqn(t, l, "signed");
        return 0;
    case 't': return l == 7 && cxm_eqn(t, l, "typedef");
    case 'u': return (l == 5 && cxm_eqn(t, l, "union")) || (l == 8 && cxm_eqn(t, l, "unsigned"));
    case 'v': return (l == 4 && cxm_eqn(t, l, "void")) || (l == 8 && cxm_eqn(t, l, "volatile"));
    case '_':
        if (l == 5) return cxm_eqn(t, l, "_Bool");
        if (l == 7) return cxm_eqn(t, l, "__const");
        if (l == 8) return cxm_eqn(t, l, "_Complex") || cxm_eqn(t, l, "__inline");
        if (l == 9) return cxm_eqn(t, l, "_Noreturn");
        if (l == 10) return cxm_eqn(t, l, "_Imaginary") || cxm_eqn(t, l, "__inline__") || cxm_eqn(t, l, "__restrict") || cxm_eqn(t, l, "__signed__");
        if (l == 12) return cxm_eqn(t, l, "__restrict__") || cxm_eqn(t, l, "__volatile__");
        if (l == 13) return cxm_eqn(t, l, "__extension__") || cxm_eqn(t, l, "_Thread_local");
        return 0;
    }
    return 0;
}
char cxm_direct_m[CXM_MAXU][CXM_MAXU];
int cxm_lhd[256]; int cxm_lhn[CXM_LOCS];
static void cxm_locreset(void) { cxm_nloc = 0; cxm_i_st(cxm_lhd, 0, (long)sizeof(cxm_lhd)); }
int cxm_addloc(int u, char *t, int l) {
    int i; int h;
    if (l <= 0 || l >= CXM_SYMW) return 0;
    h = 0; { int k = 0; while (k < l) { h = (h * 31 + (t[k] & 255)) & 65535; k = k + 1; } h = h & 255; }
    i = cxm_lhd[h];
    while (i) { i = i - 1; if (cxm_locu[i] == u && cxm_eqn(t, l, cxm_locn[i])) return 0; i = cxm_lhn[i]; }
    if (cxm_nloc >= CXM_LOCS) { cxm_start(u, 1); cxm_m("too many local declarations for the call check"); return cxm_fail(); }
    cxm_cpyn(cxm_locn[cxm_nloc], t, l, CXM_SYMW);
    cxm_locu[cxm_nloc] = u;
    cxm_lhn[cxm_nloc] = cxm_lhd[h]; cxm_lhd[h] = cxm_nloc + 1;
    cxm_nloc = cxm_nloc + 1;
    return 0;
}
/* 1 when unit u defines the name or directly uses the module that exports it */
int cxm_sees(int u, char *nm) {
    int i; int k; int v; int h;
    h = cxm_hv(nm);
    if (cxm_nloc > 0) {
        i = cxm_lhd[h & 255];
        while (i) { i = i - 1; if (cxm_locu[i] == u && cxm_eq(cxm_locn[i], nm)) return 1; i = cxm_lhn[i]; }
    }
    k = 0;
    while (k < cxm_nuse[u]) {
        v = cxm_use[u][k];
        /* a symbol-level use shows only its symbol, under the alias when it has one: walk that name's chain */
        if (!cxm_usym[u][k][0]) i = cxm_hd[h];
        else if (cxm_eq(cxm_ualias[u][k][0] ? cxm_ualias[u][k] : cxm_usym[u][k], nm)) i = cxm_hd[cxm_hv(cxm_usym[u][k])];
        else i = 0;
        while (i) {
            i = i - 1;
            if (cxm_symk[i] == 0 && cxm_symu[i] == v && cxm_eq(cxm_sym[i], cxm_usym[u][k][0] ? cxm_usym[u][k] : nm)) return 1;
            i = cxm_hn[i];
        }
        k = k + 1;
    }
    return 0;
}
/* kind 0 (module export) or kind 2 (a non-module unit's function). At most one: collisions already refused two. */
int cxm_owner(char *nm, int *ou) {
    int i; int a; int p;                             /* the chain runs from the highest index down: the lowest match wins, as a linear scan would */
    a = 0 - 1; p = 0 - 1;
    i = cxm_hd[cxm_hv(nm)];
    while (i) {
        i = i - 1;
        if (cxm_eq(cxm_sym[i], nm)) { if (cxm_symk[i] == 0 || cxm_symk[i] == 2) a = i; else if (cxm_symk[i] == 3) p = i; }
        i = cxm_hn[i];
    }
    if (a >= 0) { *ou = cxm_symu[a]; return 1; }
    if (p >= 0) { *ou = cxm_symu[p]; return 2; }   /* kind 3: a module's function that is not public */
    return 0;
}
int cxm_base(char *p, char *out) {
    int n; int b;
    n = cxm_len(p); b = n;
    while (b > 0 && p[b - 1] != '/') b = b - 1;
    return cxm_cpy(out, p + b, CXM_NAMEW);
}
int cxm_callerr(int u, int line, char *nm, int owner) {
    char base[CXM_NAMEW]; char who[CXM_NAMEW]; int i; int pub;
    cxm_start(u, line);
    i = 0; pub = 0;
    while (i < cxm_nsym) { if (cxm_symu[i] == owner && (cxm_symk[i] == 0 || cxm_symk[i] == 2) && cxm_eq(cxm_sym[i], nm)) pub = 1; i = i + 1; }
    if (!pub) { cxm_m("call to undeclared function "); cxm_m(nm); cxm_m(" (private to "); cxm_m(cxm_name[owner]); cxm_m(")"); return cxm_fail(); }
    cxm_m("call to undeclared function "); cxm_m(nm); cxm_m(" (declared in ");
    if (cxm_lib[owner] && cxm_name[owner][0]) cxm_m(cxm_name[owner]);
    else { cxm_base(cxm_arg[owner], who); cxm_m(who); }
    cxm_m(", which "); cxm_base(cxm_arg[u], base); cxm_m(base); cxm_m(" does not use)");
    return cxm_fail();
}
int cxm_isskip(char *t, int l) {
    if (t[0] != '_' && t[0] != 'a') return 0;
    if (cxm_eqn(t, l, "__attribute__") || cxm_eqn(t, l, "__attribute")) return 1;
    if (cxm_eqn(t, l, "__asm__") || cxm_eqn(t, l, "__asm") || cxm_eqn(t, l, "asm")) return 1;
    if (cxm_eqn(t, l, "__declspec") || cxm_eqn(t, l, "_Alignas")) return 1;
    return 0;
}
int cxm_unitinc;
/* index of the last non-blank byte in s[b..tb), or -1 */
int cxm_backc(char *s, int b, int tb) {
    int p;
    p = tb - 1;
    while (p >= b && (s[p] & 255) <= 32) p = p - 1;
    return p;
}
/* 1 when the previous token is a name that makes `NAME (` a declarator (`type NAME (`), not a statement keyword */
int cxm_declprev(char *s, int b, int p) {
    int q;
    if (p < b || !cxm_idch(s[p] & 255)) return 0;
    q = p;
    while (q > b && cxm_idch(s[q - 1] & 255)) q = q - 1;
    if (s[q] >= '0' && s[q] <= '9') return 0;
    if (cxm_eqn(s + q, p - q + 1, "return") || cxm_eqn(s + q, p - q + 1, "else") || cxm_eqn(s + q, p - q + 1, "case")) return 0;
    if (cxm_eqn(s + q, p - q + 1, "do") || cxm_eqn(s + q, p - q + 1, "goto") || cxm_eqn(s + q, p - q + 1, "sizeof")) return 0;
    return 1;
}
/* 1 when the unit has a quoted or angle #include line (its headers may declare names this scan cannot see) */
int cxm_hasinc(void) {
    int i; int j;
    i = 0;
    while (i < cxm_nsrc) {
        j = i;
        while (j < cxm_nsrc && (cxm_src[j] == ' ' || cxm_src[j] == '\t')) j = j + 1;
        if (j < cxm_nsrc && cxm_src[j] == '#') {
            j = j + 1;
            while (j < cxm_nsrc && (cxm_src[j] == ' ' || cxm_src[j] == '\t')) j = j + 1;
            if (j + 7 <= cxm_nsrc && cxm_eqn(cxm_src + j, 7, "include")) return 1;
        }
        while (i < cxm_nsrc && cxm_src[i] != '\n') i = i + 1;
        i = i + 1;
    }
    return 0;
}
/* one file-scope item. A declaration's function declarator is local. Anything else followed by '(' is a call,
   except a member call (`.NAME(`, `->NAME(`), a `type NAME(` declarator, a `(*NAME)` function pointer, and any
   name in a unit that has an #include. A call whose name some other unit defines, and this unit cannot see, is refused. */
int cxm_is_indecl_before_inner(char *s, int b, int tb) {
    int p = tb - 1;
    int pd = 0;
    unsigned char *cht = cxm_cht;
    while (p >= b) {
        char c = s[p];
        if (c == ')' || c == ']') { pd = pd + 1; p = p - 1; continue; }
        if (c == '(' || c == '[') { if (pd > 0) pd = pd - 1; else break; p = p - 1; continue; }
        if (pd == 0) {
            if (c == '=') return 0;
            if (c == '{' || c == '}' || c == ';') break;
            if (cht[(unsigned char)c] & 1) {
                int we = p + 1;
                while (p > b && (cht[(unsigned char)s[p - 1]] & 1)) p = p - 1;
                if (!(cht[(unsigned char)s[p]] & 4) && cxm_declword(s + p, we - p)) return 1;
                p = p - 1;
                continue;
            }
        }
        p = p - 1;
    }
    return 0;
}
int cxm_scanreg(int u, char *s, int b, int e, int line) {
    int i; int from; int paren;
    int p_lp = -1, p_rp = -1, p_dq = -1, p_sq = -1;
    unsigned char *cht = cxm_cht;
    i = b; from = b; paren = 0;
    while (i < e) {
        char c;
        if (p_lp < i) { long r = cxm_i_ch(s + i, '(', (long)(e - i)); p_lp = (r >= 0) ? (i + (int)r) : e; }
        if (p_rp < i) { long r = cxm_i_ch(s + i, ')', (long)(e - i)); p_rp = (r >= 0) ? (i + (int)r) : e; }
        if (p_dq < i) { long r = cxm_i_ch(s + i, '"', (long)(e - i)); p_dq = (r >= 0) ? (i + (int)r) : e; }
        if (p_sq < i) { long r = cxm_i_ch(s + i, 39, (long)(e - i)); p_sq = (r >= 0) ? (i + (int)r) : e; }
        i = p_lp;
        if (p_rp < i) i = p_rp;
        if (p_dq < i) i = p_dq;
        if (p_sq < i) i = p_sq;
        if (i >= e) break;
        c = s[i];
        if (c == '"' || c == 39) {
            i = i + 1;
            while (i < e && s[i] != c) { if (s[i] == '\\') i = i + 1; i = i + 1; }
            if (i < e) i = i + 1;
            continue;
        }
        if (c == ')') {
            int te = cxm_backc(s, b, i);
            if (te >= b && (cht[(unsigned char)s[te]] & 1)) {
                int tb = te;
                while (tb > b && (cht[(unsigned char)s[tb - 1]] & 1)) tb = tb - 1;
                if (!(cht[(unsigned char)s[tb]] & 4)) {
                    int p1 = cxm_backc(s, b, tb);
                    if (p1 >= b && s[p1] == '*') {
                        int p2 = cxm_backc(s, b, p1);
                        if (p2 >= b && s[p2] == '(' && cxm_addloc(u, s + tb, te - tb + 1)) return 1;
                    }
                }
            }
            if (paren > 0) paren = paren - 1;
            i = i + 1;
            continue;
        }
        /* c == '(' */
        {
            int te = cxm_backc(s, b, i);
            if (te >= b && (cht[(unsigned char)s[te]] & 1)) {
                int tb = te;
                while (tb > b && (cht[(unsigned char)s[tb - 1]] & 1)) tb = tb - 1;
                if (!(cht[(unsigned char)s[tb]] & 4)) {
                    int tl = te - tb + 1;
                    if (cxm_isskip(s + tb, tl)) {
                        int d = 1;
                        i = i + 1;
                        while (i < e && d > 0) {
                            char sc = s[i];
                            if (sc == '(') { d = d + 1; i = i + 1; }
                            else if (sc == ')') { d = d - 1; i = i + 1; }
                            else if (sc == '"' || sc == 39) {
                                i = i + 1;
                                while (i < e && s[i] != sc) { if (s[i] == '\\') i = i + 1; i = i + 1; }
                                if (i < e) i = i + 1;
                            } else {
                                i = i + 1;
                            }
                        }
                        continue;
                    }
                    if (paren == 0 && cxm_is_indecl_before_inner(s, b, tb)) {
                        if (cxm_addloc(u, s + tb, tl)) return 1;
                    } else if (!((tl == 2 && s[tb] == 'i' && s[tb + 1] == 'f') ||
                                 (tl == 3 && s[tb] == 'f' && s[tb + 1] == 'o' && s[tb + 2] == 'r') ||
                                 (tl == 5 && s[tb] == 'w' && cxm_eqn(s + tb, 5, "while")) ||
                                 (tl == 6 && ((s[tb] == 's' && (cxm_eqn(s + tb, 6, "switch") || cxm_eqn(s + tb, 6, "sizeof"))) ||
                                              (s[tb] == 'r' && cxm_eqn(s + tb, 6, "return"))))) &&
                               !cxm_ismac(s + tb, tl)) {
                        char nm[CXM_SYMW]; int owner; int pc;
                        cxm_cpyn(nm, s + tb, tl, CXM_SYMW);
                        pc = cxm_backc(s, b, tb);
                        if (pc >= b && (s[pc] == '.' || (s[pc] == '>' && pc > b && s[pc - 1] == '-'))) { paren = paren + 1; i = i + 1; continue; }
                        if (cxm_declprev(s, b, pc)) { if (cxm_addloc(u, nm, tl)) return 1; paren = paren + 1; i = i + 1; continue; }
                        if (cxm_unitinc) { paren = paren + 1; i = i + 1; continue; }
                        {
                            int ow = cxm_owner(nm, &owner);
                            if (ow && owner != u && !(ow == 1 && cxm_direct_m[u][owner]) && !cxm_sees(u, nm)) {
                                while (from < tb) { if (s[from] == '\n') line = line + 1; from = from + 1; }
                                cxm_callerr(u, line, nm, owner); cxm_badcalls = 1;
                            }
                        }
                    }
                }
            }
            paren = paren + 1;
            i = i + 1;
            continue;
        }
    }
    return 0;
}
int cxm_chunk_en;
int cxm_res_phase;
int cxm_res_u;

static void cxm_set_chunk(int en) { cxm_chunk_en = en ? 1 : 0; if (!en) { cxm_res_phase = 0; cxm_res_u = 0; } }
static void cxm_set_strict_r1(int en) { cxm_strict_r1 = en ? 1 : 0; }

static void cxm_build_direct_m(void) {
    int u = 0;
    int changed = 1;
    cxm_i_st(cxm_direct_m, 0, (long)sizeof(cxm_direct_m));
    while (u < cxm_n) {
        int k = 0;
        while (k < cxm_nuse[u]) {
            if (!cxm_usym[u][k][0]) cxm_direct_m[u][cxm_use[u][k]] = 1;
            k = k + 1;
        }
        u = u + 1;
    }
    while (changed) {
        changed = 0;
        u = 0;
        while (u < cxm_n) {
            int m = 0;
            while (m < cxm_n) {
                if (cxm_direct_m[u][m]) {
                    int k = 0;
                    while (k < cxm_nuse[m]) {
                        if (cxm_use_pub[m][k] && !cxm_direct_m[u][cxm_use[m][k]]) {
                            cxm_direct_m[u][cxm_use[m][k]] = 1;
                            changed = 1;
                        }
                        k = k + 1;
                    }
                }
                m = m + 1;
            }
            u = u + 1;
        }
    }
}

int cxm_checkcalls_unit_inner(int u) {
    int r; int i; int n; char *s;
    if (!cxm_iscx[u] || cxm_hasinc_u[u]) return 0;
    cxm_locreset();
    if (cxm_coff[u] >= 0) {
        n = cxm_clen[u];
        cxm_i_cp(cxm_src, cxm_cache + cxm_coff[u], (long)n);
        cxm_src[n] = 0;
        cxm_nsrc = n;
    } else {
        r = cxm_load(cxm_arg[u], u);
        if (r > 0) return 1;
        if (r < 0) return 0;
    }
    cxm_unitinc = 0;
    cxm_macreset();
    s = cxm_src; n = cxm_nsrc; i = 0;
    while (i < n) {
        long hp = cxm_i_ch(s + i, '#', (long)(n - i));
        int p; int q;
        if (hp < 0) break;
        p = i + (int)hp;
        q = p - 1;
        while (q >= 0 && (s[q] == ' ' || s[q] == '\t')) q = q - 1;
        if (q < 0 || (s[q] == '\n' && (q == 0 || s[q - 1] != 1))) {
            int e = p; int a; int b; int wb; int we; int k;
            while (e < n && !(s[e] == '\n' && (e == 0 || s[e - 1] != 1))) e = e + 1;
            b = cxm_id(s, p + 1, e, &a);
            if (cxm_eqn(s + a, b - a, "define")) {
                we = cxm_id(s, b, e, &wb);
                if (we > wb) cxm_addmac(s, wb, we - wb);
            }
            k = p;
            while (k < e) {
                if (s[k] == '\n') { k = k + 1; continue; }
                {
                    long nl = cxm_i_ch(s + k, '\n', (long)(e - k));
                    int cnt = (nl >= 0) ? (int)nl : (e - k);
                    if (cnt > 0) cxm_i_st(s + k, ' ', (long)cnt);
                    k = k + cnt;
                }
            }
            i = e;
        } else {
            i = p + 1;
        }
    }
    if (cxm_scanreg(u, cxm_src, 0, cxm_nsrc, 1)) return 1;
    return 0;
}

/* reload each .cx unit and refuse a call that would be compiled as an implicit declaration */
int cxm_checkcalls(void) {
    int u;
    cxm_locreset(); cxm_badcalls = 0;
    cxm_build_direct_m();
    u = 0;
    while (u < cxm_n) {
        if (cxm_checkcalls_unit_inner(u)) return 1;
        u = u + 1;
    }
    return cxm_badcalls;
}
/* the program's units: paths[0..n) as given (the command line), then every module their `use` closure reaches.
   0 with cxm_n units (cxm_arg[u] is the path to compile, the given string for a command-line unit), 1 refused. */
int cxm_plan_inner(char **paths, int n) {
    int u; int k; int t; int v; int r; int direct; int done;
    cxm_cht_init();
    if (!cxm_chunk_en || cxm_res_phase == 0) {
        cxm_n = 0; cxm_on = 1; cxm_symreset(); cxm_nift = 0; cxm_ntopo = 0; cxm_nstk = 0; cxm_nren = 0; cxm_ncache = 0; cxm_rc_n = 0; cxm_rc_has = 0; cxm_pack_u = -1;
        cxm_rootn = 0;
        u = 0;
        while (u < n) {
            char tmp_path[CXM_PATHW];
            char tmp_canon[CXM_PATHW];
            int dup = 0;
            int dk = 0;
            if (cxm_norm(paths[u], tmp_path)) cxm_cpy(tmp_path, paths[u], CXM_PATHW);
            cxm_canon_of_inner(tmp_path, tmp_canon);
            while (dk < cxm_rootn) {
                if (cxm_canon[dk][0] && cxm_eq(cxm_canon[dk], tmp_canon)) { dup = 1; break; }
                dk = dk + 1;
            }
            if (!dup) {
                if (cxm_rootn >= CXM_MAXU) { cxm_start(0 - 1, 0); cxm_m("more than "); cxm_md(CXM_MAXU); cxm_m(" units in one program"); cxm_on = 0; return cxm_fail(); }
                cxm_arg[cxm_rootn] = paths[u];
                cxm_cpy(cxm_path[cxm_rootn], tmp_path, CXM_PATHW);
                cxm_cpy(cxm_canon[cxm_rootn], tmp_canon, CXM_PATHW);
                cxm_stemof(paths[u], cxm_stem[cxm_rootn]); cxm_cpy(cxm_name[cxm_rootn], cxm_stem[cxm_rootn], CXM_NAMEW);
                cxm_iscx[cxm_rootn] = cxu_iscxunit(paths[u]); cxm_lib[cxm_rootn] = 0; cxm_nuse[cxm_rootn] = 0;
                cxm_rootn = cxm_rootn + 1;
            }
            u = u + 1;
        }
        cxm_n = cxm_rootn;
        cxm_res_phase = 1;
        cxm_res_u = 0;
    } else {
        u = 0;
        while (u < cxm_n) {
            cxm_arg[u] = (u < cxm_rootn) ? paths[u] : cxm_path[u];
            u = u + 1;
        }
    }
    if (cxm_res_phase <= 1) {
        u = cxm_res_u;
        done = 0;
        while (u < cxm_n) {                              /* breadth-first: the list grows while it is walked */
            cxm_full[u][0] = 0; cxm_typ[u][0] = 0; cxm_ninc[u] = 0; cxm_color[u] = 0; cxm_bodysrc[u][0] = 0; cxm_hasinc_u[u] = 0; cxm_coff[u] = 0 - 1; cxm_clen[u] = 0;
            k = 0; while (k < CXM_MAXU) { cxm_reach[u][k] = 0; k = k + 1; }
            if (cxm_iscx[u]) {
                r = cxm_load_fast_inner(cxm_arg[u], u);
                if (r > 0) { cxm_on = 0; return 1; }
                if (r == 0 && cxm_scan(u, 0)) { cxm_on = 0; return 1; }
            }
            u = u + 1;
            done = done + 1;
            if (cxm_chunk_en && done >= 15 && u < cxm_n) {
                cxm_res_phase = 1; cxm_res_u = u; return 97;
            }
        }
        u = 0;
        while (u < cxm_n) { if (cxm_color[u] == 0 && cxm_dfs(u)) { cxm_on = 0; return 1; } u = u + 1; }
        t = 0;
        while (t < cxm_ntopo) {                          /* reach = the transitive closure of use (single pass in topo order) */
            u = cxm_topo[t];
            k = 0;
            while (k < cxm_nuse[u]) {
                v = cxm_use[u][k];
                cxm_reach[u][v] = 1;
                r = 0; while (r < cxm_n) { if (cxm_reach[v][r]) cxm_reach[u][r] = 1; r = r + 1; }
                k = k + 1;
            }
            t = t + 1;
        }
        r = 0; u = 0; while (u < cxm_n) { if (cxm_lib[u]) r = 1; u = u + 1; }
        if (r == 0) { cxm_res_phase = 0; cxm_res_u = 0; return 0; }  /* no module: every list stays as it was */
        cxm_res_phase = 3;
        cxm_res_u = 0;
        if (cxm_chunk_en && done >= 15) return 97;
    }
    if (cxm_res_phase <= 3) {
        u = cxm_res_u;
        done = 0;
        while (u < cxm_n) {
            if (cxm_iscx[u]) {
                r = cxm_load(cxm_arg[u], u);
                if (r > 0) { cxm_on = 0; return 1; }
                if (r < 0) { u = u + 1; continue; }      /* a missing command-line source: the driver names it */
                {
                    int saved_nc = cxm_ncache;
                    if (cxm_ncache + cxm_nsrc <= CXM_CACHE_CAP) {
                        cxm_coff[u] = cxm_ncache;
                        cxm_clen[u] = cxm_nsrc;
                        cxm_i_cp(cxm_cache + cxm_ncache, cxm_src, (long)cxm_nsrc);
                        cxm_ncache = cxm_ncache + cxm_nsrc;
                    }
                    cxm_srcsha(u);
                    if (cxm_scan(u, 1) || cxm_project(u, cxm_lib[u])) { cxm_on = 0; return 1; }
                    if (cxm_hasinc_u[u] && cxm_coff[u] >= 0) {
                        cxm_ncache = saved_nc;
                        cxm_coff[u] = 0 - 1;
                        cxm_clen[u] = 0;
                    }
                }
            }
            u = u + 1;
            done = done + 1;
            if (cxm_chunk_en && done >= 15 && u < cxm_n) {
                cxm_res_phase = 3; cxm_res_u = u; return 97;
            }
        }
        if (cxm_usechk()) { cxm_on = 0; return 1; }
        if (cxm_collisions()) { cxm_on = 0; return 1; }
        cxm_badcalls = 0;
        cxm_res_phase = 4;
        cxm_res_u = 0;
        if (cxm_chunk_en && done >= 10) return 97;
    }
    if (cxm_res_phase <= 4) {
        cxm_locreset();
        cxm_build_direct_m();
        u = cxm_res_u;
        done = 0;
        while (u < cxm_n) {
            if (cxm_checkcalls_unit_inner(u)) { cxm_on = 0; return 1; }
            u = u + 1;
            done = done + 1;
            if (cxm_chunk_en && done >= 20 && u < cxm_n) {
                cxm_res_phase = 4; cxm_res_u = u; return 97;
            }
        }
        if (cxm_badcalls) { cxm_on = 0; return 1; }
        cxm_res_phase = 5;
        cxm_res_u = 0;
        if (cxm_chunk_en && done >= 15) return 97;
    }
    u = 0;
    while (u < cxm_n) {
        if (cxm_lib[u]) {
            if (cxm_text(u, 1, 0, 0) || cxm_put(cxm_full[u])) { cxm_on = 0; return 1; }
            if (cxm_te[u] > cxm_tb[u] && (cxm_text(u, 0, 0, 0) || cxm_put(cxm_typ[u]))) { cxm_on = 0; return 1; }
        }
        u = u + 1;
    }
    u = 0;
    while (u < cxm_n) {                              /* each unit: its use closure, dependencies first */
        if (cxm_iscx[u]) {
            t = 0;
            while (t < cxm_ntopo) {
                v = cxm_topo[t];
                if (v != u && cxm_reach[u][v]) {
                    int direct = 0, full = 0, anysym = 0;
                    k = 0;
                    while (k < cxm_nuse[u]) {
                        if (cxm_use[u][k] == v) {
                            direct = 1;
                            if (cxm_usym[u][k][0]) anysym = 1; else full = 1;
                        }
                        k = k + 1;
                    }
                    if (direct) {
                        if (full) {
                            cxm_inc[u][cxm_ninc[u]] = 2 * v + 1; cxm_ninc[u] = cxm_ninc[u] + 1;
                        } else if (anysym) {
                            k = 0;
                            while (k < cxm_nuse[u]) {
                                if (cxm_use[u][k] == v && cxm_usym[u][k][0]) {
                                    if (cxm_text(v, 1, cxm_usym[u][k], cxm_ualias[u][k]) || cxm_put(cxm_renpool[cxm_nren])) { cxm_on = 0; return 1; }
                                    cxm_inc[u][cxm_ninc[u]] = 0 - (cxm_nren + 1); cxm_nren = cxm_nren + 1; cxm_ninc[u] = cxm_ninc[u] + 1;
                                }
                                k = k + 1;
                            }
                            if (!cxm_bodysrc[v][0]) {
                                if (cxm_rewrite_multi(u, v, cxm_bodysrc[v])) { cxm_on = 0; return 1; }
                            }
                        }
                    }
                    else if (cxm_typ[v][0]) { cxm_inc[u][cxm_ninc[u]] = 2 * v; cxm_ninc[u] = cxm_ninc[u] + 1; }
                }
                t = t + 1;
            }
        }
        u = u + 1;
    }
    cxm_res_phase = 0;
    cxm_res_u = 0;
    return 0;
}
int cxm_plan(char **paths, int n) {
    if (n < 0) { cxm_funit = 1; n = 0 - n; } else { cxm_funit = 0; }
    int rc;
    if (!cxm_chunk_en || cxm_res_phase == 0) cxm_warn_reset();
    rc = cxm_plan_inner(paths, n);
    if (rc != 97) cxm_warn_summary();
    return rc;
}
/* the k-th interface file unit u is compiled with (after cx.h and the -include list) */
char *cxm_incpath(int u, int k) { int x; x = cxm_inc[u][k]; if (x < 0) return cxm_renpool[0 - x - 1]; return (x & 1) ? cxm_full[x / 2] : cxm_typ[x / 2]; }
int cxm_nincof(char *path) { int u; u = cxm_find(path); return u >= 0 ? cxm_ninc[u] : 0; }
/* -cx-plan: index, path, forced includes (cx.h for a .cx unit, the -include list, the interfaces), one unit a line */
int cxm_planprint(char **opt, int nopt) {
    int u; int k; int lim = cxm_funit ? cxm_rootn : cxm_n;
    u = 0;
    while (u < lim) {
        cxm_nout = 0;
        cxm_nmsg = 0; cxm_md(u); cxm_on2(cxm_msg, cxm_nmsg);
        cxm_o("\t"); cxm_o(cxm_bodysrc[u][0] ? cxm_bodysrc[u] : cxm_arg[u]);
        if (cxm_iscx[u]) cxm_o("\tcx.h");
        k = 0; while (k < nopt) { cxm_o("\t"); cxm_o(opt[k]); k = k + 1; }
        k = 0; while (k < cxm_ninc[u]) { cxm_o("\t"); cxm_o(cxm_incpath(u, k)); k = k + 1; }
        cxm_o("\n");
        cxm_say(1, cxm_out, cxm_nout);
        u = u + 1;
    }
    return 0;
}
/* -cx-interface M.cx: the CXIF of one module, printed */
int cxm_interface_inner(char *path) {
    int r;
    cxm_cht_init();
    cxm_on = 0; cxm_n = 1; cxm_symreset(); cxm_nift = 0;
    cxm_arg[0] = path;
    if (cxm_norm(path, cxm_path[0])) cxm_cpy(cxm_path[0], path, CXM_PATHW);
    cxm_stemof(path, cxm_stem[0]); cxm_cpy(cxm_name[0], cxm_stem[0], CXM_NAMEW);
    r = cxm_load(path, 0);
    if (r < 0) { cxm_start(0 - 1, 0); cxm_m("cannot read "); cxm_m(path); return cxm_fail(); }
    if (r > 0) return 1;
    cxm_srcsha(0);
    if (cxm_scan(0, 1) || cxm_project(0, 1) || cxm_text(0, 1, 0, 0)) return 1;
    cxm_say(1, cxm_out, cxm_nout);
    return 0;
}
int cxm_interface(char *path) {
    cxm_warn_reset();
    int rc = cxm_interface_inner(path);
    cxm_warn_summary();
    return rc;
}

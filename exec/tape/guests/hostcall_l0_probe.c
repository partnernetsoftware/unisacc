/* exec/tape/guests/hostcall_l0_probe.cx -- Tape guest probing L0 hostcall bridge.
 *
 * Mode 4 binary argv[1]: unsigned long long bin_blk[2] = { buf_ptr, buf_len }.
 * Buffer layout (4096 bytes):
 *   [0..255]    NUL-terminated file path
 *   [256..383]  long long hdr[16]
 *     hdr[0] = op:
 *       0: open -> fstat -> read(all) -> lseek(SEEK_SET, 6) -> read(rest) -> close
 *          writes hdr[1..7] = { fd_ok, fstat_rc, st_size, rd1_rc, lseek_rc, rd2_rc, close_rc }
 *          [512..767]  = rd1 bytes
 *          [768..1023] = rd2 bytes
 *       1: read(fd, oob_ptr, 16) -> hdr[1] = -errno (expect -14 / -EFAULT)
 *       2: open(oob_ptr, O_RDONLY, 0) -> hdr[1] = -errno (expect -14 / -EFAULT)
 *       3: fstat(fd, oob_ptr) -> hdr[1] = -errno (expect -14 / -EFAULT)
 */

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

static const char g_probe_abi_tag[] = "HOSTL0P1";

int main(int argc, char **argv) {
    unsigned long long *blk;
    unsigned char *buf;
    unsigned long long blen;
    long long *hdr;
    const char *path;
    long long op;

    if (argc < 2 || !argv[1]) return 16;
    blk = (unsigned long long *)argv[1];
    buf = (unsigned char *)blk[0];
    blen = blk[1];
    if (!buf || blen < 4096ULL) return 16;
    if (g_probe_abi_tag[0] != 'H') return 16;

    path = (const char *)buf;
    hdr = (long long *)(buf + 256);
    op = hdr[0];

    if (op == 0LL) {
        int fd;
        struct stat st;
        long r1, r2, sk;
        int frc, crc;

        fd = open(path, O_RDONLY, 0);
        if (fd < 0) {
            hdr[1] = (long long)(-errno);
            return 1;
        }
        hdr[1] = 1LL;

        frc = fstat(fd, &st);
        hdr[2] = frc < 0 ? (long long)(-errno) : 0LL;
        hdr[3] = frc == 0 ? (long long)st.st_size : -1LL;

        r1 = read(fd, buf + 512, 256);
        hdr[4] = r1 < 0 ? (long long)(-errno) : (long long)r1;

        sk = (long)lseek(fd, 6, SEEK_SET);
        hdr[5] = sk < 0 ? (long long)(-errno) : (long long)sk;

        r2 = read(fd, buf + 768, 256);
        hdr[6] = r2 < 0 ? (long long)(-errno) : (long long)r2;

        crc = close(fd);
        hdr[7] = crc < 0 ? (long long)(-errno) : 0LL;
        return 0;
    }

    if (op == 1LL) {
        int fd = open(path, O_RDONLY, 0);
        long r;
        if (fd < 0) { hdr[1] = (long long)(-errno); return 1; }
        errno = 0;
        r = read(fd, (void *)0x1000ULL, 16);
        hdr[1] = r < 0 ? (long long)(-errno) : (long long)r;
        (void)close(fd);
        return 0;
    }

    if (op == 2LL) {
        int fd;
        errno = 0;
        fd = open((const char *)0x1000ULL, O_RDONLY, 0);
        hdr[1] = fd < 0 ? (long long)(-errno) : (long long)fd;
        if (fd >= 0) (void)close(fd);
        return 0;
    }

    if (op == 3LL) {
        int fd = open(path, O_RDONLY, 0);
        int frc;
        if (fd < 0) { hdr[1] = (long long)(-errno); return 1; }
        errno = 0;
        frc = fstat(fd, (struct stat *)0x1000ULL);
        hdr[1] = frc < 0 ? (long long)(-errno) : (long long)frc;
        (void)close(fd);
        return 0;
    }

    return 16;
}

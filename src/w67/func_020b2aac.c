#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[2];
} UnkB2_020b2aac;

typedef struct {
    u16 count;
    char name[0x82];
} UnkHdr_020b2aac;

extern char data_02113614[];

s32 func_020b3860(char *buf, s32 len);
BOOL func_020b1eb8(char *s);
void func_020b2864(void *r, char *key, char *val);
s32 func_020d680c(char *dst, const char *fmt, ...);
u32 func_020e378c(const char *s);

void func_020b2aac(void *r, char *buf, s32 len) {
    UnkHdr_020b2aac hdr;
    s32 cnt;
    char *names;
    s32 ncols;
    s32 k;
    s32 row;
    s32 c;
    s32 n;
    char *key;
    char *val;

    while (*buf != 0) {
        n = func_020b3860(buf, len);
        if (n < 0) {
            return;
        }
        key = buf;
        len -= n;
        buf += n;
        n = func_020b3860(buf, len);
        if (n < 0) {
            return;
        }
        val = buf;
        buf += n;
        len -= n;
        if (!func_020b1eb8(key)) {
            func_020b2864(r, key, val);
        }
    }
    buf++;
    len--;
    for (k = 0; k < 2; k++) {
        if (len < 2) {
            return;
        }
        {
            u8 *d = (u8 *)&hdr.count;
            d[0] = ((u8 *)buf)[0];
            d[1] = ((u8 *)buf)[1];
        }
        len -= 2;
        buf += 2;
        names = buf;
        hdr.count = (u16)(((hdr.count >> 8) & 0xff) | ((hdr.count << 8) & 0xff00));
        ncols = 0;
        while (*buf != 0) {
            n = func_020b3860(buf, len);
            if (n < 0 || n > 100) {
                return;
            }
            buf += n;
            ncols++;
            len -= n;
        }
        row = 0;
        cnt = hdr.count;
        buf++;
        len--;
        for (; row < cnt; row++) {
            char *col = names;
            for (c = 0; c < ncols; c++) {
                if ((n = func_020b3860(buf, len)) < 0) {
                    return;
                }
                func_020d680c(hdr.name, data_02113614, col, row);
                func_020b2864(r, hdr.name, buf);
                buf += n;
                len -= n;
                col += func_020e378c(col) + 1;
            }
        }
    }
}

#pragma thumb reset

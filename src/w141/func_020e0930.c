#include <nitro/types.h>

typedef struct UnkStream_020e0930 {
    u32 f00;          /* 0x00 */
    u32 m0 : 2;       /* 0x04 */
    u32 mOpen : 3;
    u32 mIo : 2;
    u32 mKind : 3;
    u32 m10 : 2;
    u32 mBin : 1;
    u32 mRest : 19;
    u32 sIo : 3;      /* 0x08 */
    u32 sRest : 29;
    u8 eof;           /* 0x0c */
    u8 err;           /* 0x0d */
    u8 pend[2];       /* 0x0e */
    u8 pad10[0x1c - 0x10];
    u8 *buf;          /* 0x1c */
    u32 bufSize;      /* 0x20 */
    u8 *cur;          /* 0x24 */
    u32 avail;        /* 0x28 */
    u32 f2c;          /* 0x2c */
    u32 saved;        /* 0x30 */
} UnkStream_020e0930;

int func_020e49b8(UnkStream_020e0930 *f, int mode);
int func_020e0734(void);
int func_020e07e4(UnkStream_020e0930 *f, u32 *got, int direct);
void func_020e07d0(UnkStream_020e0930 *f);
void func_020e1294(void *dst, const void *src, u32 n);

#pragma thumb on

u32 func_020e0930(void *dst, u32 size, u32 count, UnkStream_020e0930 *f) {
    u32 n;
    u8 *oldBuf;
    u32 oldSize;
    int buffered;
    u8 *p = dst;
    u32 left;
    u32 done;

    if (func_020e49b8(f, 0) == 0) {
        func_020e49b8(f, -1);
    }
    left = size * count;
    if (left == 0 || f->err != 0 || f->mKind == 0) {
        return 0;
    }
    buffered = 1;
    if (f->mBin && f->mIo != 2) {
        buffered = 0;
    }
    if (f->sIo == 0 && (f->mOpen & 1)) {
        f->sIo = 2;
        f->avail = 0;
    }
    if (f->sIo < 2) {
        f->err = 1;
        f->avail = 0;
        return 0;
    }
    if ((f->mIo & 1) && func_020e0734() != 0) {
        f->err = 1;
        f->avail = 0;
        return 0;
    }
    done = 0;
    if (left != 0 && f->sIo >= 3) {
        do {
            if (func_020e49b8(f, 0) == 1) {
                *(u16 *)p = *(u16 *)&f->pend[f->sIo * 2];
                done += 2;
                left -= 2;
                p += 2;
            } else {
                *p = f->pend[f->sIo + 1];
                done += 1;
                left -= 1;
                p += 1;
            }
            f->sIo--;
        } while (left != 0 && f->sIo >= 3);
        if (f->sIo == 2) {
            f->avail = f->saved;
        }
    }
    if (left != 0 && (f->avail != 0 || buffered)) {
        do {
            if (f->avail == 0) {
                int r = func_020e07e4(f, NULL, 0);
                if (r != 0) {
                    if (r == 1) {
                        f->err = 1;
                        f->avail = 0;
                    } else {
                        f->sIo = 0;
                        f->eof = 1;
                        f->avail = 0;
                    }
                    left = 0;
                    break;
                }
            }
            n = f->avail;
            if (n > left) {
                n = left;
            }
            func_020e1294(p, f->cur, n);
            p += n;
            done += n;
            left -= n;
            f->cur += n;
            f->avail -= n;
        } while (left != 0 && buffered);
    }
    if (left != 0 && !buffered) {
        int r;
        oldBuf = f->buf;
        oldSize = f->bufSize;
        f->bufSize = left;
        f->buf = p;
        r = func_020e07e4(f, &n, 1);
        if (r != 0) {
            if (r == 1) {
                f->err = 1;
            } else {
                f->sIo = 0;
                f->eof = 1;
            }
            f->avail = 0;
        }
        done += n;
        f->buf = oldBuf;
        f->bufSize = oldSize;
        func_020e07d0(f);
        f->avail = 0;
    }
    return done / size;
}

#pragma thumb reset

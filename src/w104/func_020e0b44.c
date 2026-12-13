#include <nitro/types.h>

typedef struct UnkStream_020e0b44 {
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
} UnkStream_020e0b44;

int func_020e49b8(UnkStream_020e0b44 *f, int mode);
int func_020e0838(UnkStream_020e0b44 *f, u32 *put);
void func_020e07d0(UnkStream_020e0b44 *f);
void func_020e1294(void *dst, const void *src, u32 n);
u8 *func_020e1308(const void *p, int c, u32 n);

#pragma thumb on

u32 func_020e0b44(const void *src, u32 size, u32 count, UnkStream_020e0b44 *f) {
    u32 n;
    u32 done;
    u8 *oldBuf;
    int buffered;
    const u8 *p = src;
    u32 left;
    u8 *nl;
    u32 oldSize;

    if (func_020e49b8(f, 0) == 0) {
        func_020e49b8(f, -1);
    }
    left = size * count;
    if (left == 0 || f->err != 0 || f->mKind == 0) {
        return 0;
    }
    buffered = 1;
    if (f->mBin && f->mIo != 2 && f->mIo != 1) {
        buffered = 0;
    }
    if (f->sIo == 0 && (f->mOpen & 2)) {
        f->sIo = 1;
        func_020e07d0(f);
    }
    if (f->sIo != 1) {
        f->err = 1;
        f->avail = 0;
        return 0;
    }
    done = 0;
    if (left != 0 && (f->cur != f->buf || buffered)) {
        f->avail = f->bufSize - (f->cur - f->buf);
        do {
            n = f->avail;
            nl = NULL;
            if (n > left) {
                n = left;
            }
            if (f->mIo == 1 && n != 0) {
                nl = func_020e1308(p, '\n', n);
                if (nl != NULL) {
                    n = nl + 1 - p;
                }
            }
            if (n != 0) {
                func_020e1294(f->cur, p, n);
                p += n;
                left -= n;
                f->cur += n;
                f->avail -= n;
            }
            if (f->avail == 0 || nl != NULL || f->mIo == 0) {
                if (func_020e0838(f, NULL) != 0) {
                    f->err = 1;
                    f->avail = 0;
                    left = 0;
                    break;
                }
            }
            done += n;
        } while (left != 0 && buffered);
    }
    if (left != 0 && !buffered) {
        oldBuf = f->buf;
        oldSize = f->bufSize;
        f->cur = (u8 *)p + left;
        f->buf = (u8 *)p;
        f->bufSize = left;
        if (func_020e0838(f, &n) != 0) {
            f->err = 1;
            f->avail = 0;
        } else {
            done += n;
        }
        f->bufSize = oldSize;
        f->buf = oldBuf;
        func_020e07d0(f);
        f->avail = 0;
    }
    if (f->mIo != 2) {
        f->avail = 0;
    }
    return done / size;
}

#pragma thumb reset

#include <nitro/types.h>

typedef struct {
    u8 _0[0x7c];
    u16 *sendBuf;    /* 0x7c */
    u8 _80[0x86 - 0x80];
    u16 f86;         /* 0x86 */
    u8 _88[0x182 - 0x88];
    u16 f182;        /* 0x182 */
    u8 _184[0x188 - 0x184];
    u16 f188;        /* 0x188 */
} UnkWork_020df19c;

typedef struct {
    u32 _0;
    UnkWork_020df19c *work;
} UnkCtx_020df19c;

UnkCtx_020df19c *func_020de228(void);
s32 func_020de274(u32 n, u32 a, u32 b);
void func_020d74f4(void *p, u32 size);
void func_020d7510(void *p, u32 size);
s32 func_020de16c(u32 cmd, u32 n, ...);

#pragma thumb on
s32 func_020df19c(void *cb, void *arg, u16 *data, u16 size, u16 a, u16 b, u16 c) {
    u32 ok = 1;
    UnkWork_020df19c *w = func_020de228()->work;
    s32 r;

    r = func_020de274(2, 9, 10);
    if (r != 0) {
        return r;
    }
    func_020d74f4(&w->f188, 2);
    if (w->f188 == 0) {
        func_020d74f4(&w->f182, 2);
        ok = w->f182;
        func_020d74f4(&w->f86, 2);
    }
    if (data == NULL) {
        return 6;
    }
    if (ok == 0) {
        return 7;
    }
    func_020d74f4(&w->sendBuf, 2);
    if (data == w->sendBuf) {
        return 6;
    }
    if (size > 0x200) {
        return 6;
    }
    if (size == 0) {
        return 6;
    }
    func_020d7510(data, size);
    r = func_020de16c(0xf, 7, data, size, a, b, c, cb, arg);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset

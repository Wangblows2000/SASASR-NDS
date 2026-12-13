#include <nitro/types.h>

typedef struct UnkParam_020debf4 {
    void *buf;      /* 0x00 */
    u16 bufSize;    /* 0x04 */
    u8 pad06[0x14 - 6];
    u16 f14;        /* 0x14 */
    u8 pad16[0x34 - 0x16];
    u16 f34;        /* 0x34 */
    u16 f36;        /* 0x36 */
} UnkParam_020debf4;

s32 func_020de274(u32 n, ...);
void func_020dec80(UnkParam_020debf4 *p);
void func_020de114(u32 idx, u32 v);
void func_020d7510(void *p, u32 size);
s32 func_020de16c(u16 cmd, u16 n, ...);

#pragma thumb on

s32 func_020debf4(u32 cb, UnkParam_020debf4 *p) {
    s32 r = func_020de274(1, 2);
    if (r != 0) {
        return r;
    }
    if (p == NULL) {
        return 6;
    }
    if (p->bufSize != 0 && p->buf == NULL) {
        return 6;
    }
    if (p->f34 + (p->f14 ? 0x2a : 0) > 0x200 || p->f36 + (p->f14 ? 6 : 0) > 0x200) {
        return 6;
    }
    func_020dec80(p);
    func_020de114(7, cb);
    func_020d7510(p, 0x40);
    if (p->bufSize != 0) {
        func_020d7510(p->buf, p->bufSize);
    }
    r = func_020de16c(7, 1, p);
    if (r == 0) {
        r = 2;
    }
    return r;
}

#pragma thumb reset

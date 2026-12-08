#include <nitro/types.h>
typedef struct {
    u8 pad0[0x1a90];
    s32 state;
    u16 f1a94;
    u8 f1a96[2];
} UnkWork_0206dfc8;
extern UnkWork_0206dfc8 *data_0211bf58;
u32 func_0206dfc0(void);
void func_020d5174(void *dst, s32 c, u32 n);
void func_020d0b5c(void *p, u32 poly);
s32 func_020deb58(UnkWork_0206dfc8 *w, void *cb, void *arg);
#pragma thumb on
s32 func_0206dfc8(UnkWork_0206dfc8 *w, void *cb, void *arg) {
    s32 r;
    if (cb == NULL) {
        return -1;
    }
    data_0211bf58 = w;
    func_020d5174(data_0211bf58, 0, func_0206dfc0());
    data_0211bf58->state = 0;
    data_0211bf58->f1a94 = 0;
    func_020d0b5c(data_0211bf58->f1a96, 0xa001);
    r = func_020deb58(data_0211bf58, cb, arg);
    if (r == 2) {
        r = 0;
    }
    return r;
}
#pragma thumb reset

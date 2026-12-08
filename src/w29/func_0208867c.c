#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

extern const UnkCfg_w29_44 data_020fdd38;
void func_020d5040(u16 v, void *dst, u32 size);
s32 func_020deb58(void *work, void (*cb)(void *), s32 a);
void func_020de6e8(volatile u16 *p);
u16 func_020de938(void);
BOOL func_02088708(void);
void func_020887cc(void *msg);

BOOL func_0208867c(void) {
    func_020d5040(0, data_02120360->f1300, sizeof(data_02120360->f1300));
    if (func_020deb58(data_02120360, func_020887cc, 3) != 2) {
        return FALSE;
    }
    do {
        func_020de6e8(&data_02120360->f168c);
    } while (data_02120360->f168c != 2);
    data_02120360->f1648 = data_020fdd38;
    data_02120360->f1648.buf = data_02120360->f0f00;
    data_02120360->f1648.f8 = func_020de938();
    if (func_02088708()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

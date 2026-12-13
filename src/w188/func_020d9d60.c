#include <nitro/types.h>
#include <w188/tp.h>
#include <w14/hwdiv.h>

typedef struct {
    s16 x0;
    s16 y0;
    s16 xDot;
    s16 yDot;
} UnkStruct_020d9d60;

u32 func_020d83fc(void);
void func_020d8410(u32 e);

#pragma thumb on
void func_020d9d60(const UnkStruct_020d9d60 *p) {
    u32 e;
    s32 inv;

    if (p == NULL) {
        data_0212b6a4.calibOn = 0;
        return;
    }
    e = func_020d83fc();
    if (p->xDot != 0) {
        HwDiv32_w14(0x10000000, p->xDot);
        data_0212b6a4.calib.x0 = p->x0;
        data_0212b6a4.calib.xDot = p->xDot;
        inv = HwDivResult32_w14();
    } else {
        data_0212b6a4.calib.x0 = 0;
        data_0212b6a4.calib.xDot = 0;
        inv = 0;
    }
    data_0212b6a4.calib.xDotInv = inv;
    if (p->yDot != 0) {
        HwDiv32_w14(0x10000000, p->yDot);
        data_0212b6a4.calib.y0 = p->y0;
        data_0212b6a4.calib.yDot = p->yDot;
        inv = HwDivResult32_w14();
    } else {
        data_0212b6a4.calib.y0 = 0;
        data_0212b6a4.calib.yDot = 0;
        inv = 0;
    }
    data_0212b6a4.calib.yDotInv = inv;
    func_020d8410(e);
    data_0212b6a4.calibOn = 1;
}
#pragma thumb reset

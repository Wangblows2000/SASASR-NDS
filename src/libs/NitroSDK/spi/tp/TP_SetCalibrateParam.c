#include <nitro/types.h>
#include <w188/tp.h>
#include <w14/hwdiv.h>

typedef struct {
    s16 x0;
    s16 y0;
    s16 xDot;
    s16 yDot;
} UnkStruct_020d9d60;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#pragma thumb on
void TP_SetCalibrateParam(const UnkStruct_020d9d60 *p) {
    u32 e;
    s32 inv;

    if (p == NULL) {
        sWork_tp.calibOn = 0;
        return;
    }
    e = OS_DisableInterrupts();
    if (p->xDot != 0) {
        HwDiv32_w14(0x10000000, p->xDot);
        sWork_tp.calib.x0 = p->x0;
        sWork_tp.calib.xDot = p->xDot;
        inv = HwDivResult32_w14();
    } else {
        sWork_tp.calib.x0 = 0;
        sWork_tp.calib.xDot = 0;
        inv = 0;
    }
    sWork_tp.calib.xDotInv = inv;
    if (p->yDot != 0) {
        HwDiv32_w14(0x10000000, p->yDot);
        sWork_tp.calib.y0 = p->y0;
        sWork_tp.calib.yDot = p->yDot;
        inv = HwDivResult32_w14();
    } else {
        sWork_tp.calib.y0 = 0;
        sWork_tp.calib.yDot = 0;
        inv = 0;
    }
    sWork_tp.calib.yDotInv = inv;
    OS_RestoreInterrupts(e);
    sWork_tp.calibOn = 1;
}
#pragma thumb reset

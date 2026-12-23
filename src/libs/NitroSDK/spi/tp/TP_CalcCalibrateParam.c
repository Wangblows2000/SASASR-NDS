#include <nitro/types.h>
#include <w14/hwdiv.h>

#pragma thumb on

typedef struct {
    s16 x0;
    s16 y0;
    s16 xDot;
    s16 yDot;
} UnkCalib_020d9fac;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

u32 TP_CalcCalibrateParam(UnkCalib_020d9fac *cal, u16 rx1, u16 ry1, u16 dx1, u16 dy1, u16 rx2, u16 ry2, u16 dx2, u16 dy2) {
    s32 dy;
    u32 irq;
    s32 ry;
    s32 xDot;
    s32 yDot;
    s32 x0;
    s32 y0;

    if (rx1 >= 0x1000 || ry1 >= 0x1000 || rx2 >= 0x1000 || ry2 >= 0x1000) {
        return 1;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || rx1 == rx2 || ry1 == ry2) {
        return 1;
    }
    irq = OS_DisableInterrupts();
    HwDiv32_w14((rx1 - rx2) << 8, dx1 - dx2);
    ry = ry1 - ry2;
    dy = dy1 - dy2;
    xDot = HwDivResult32_w14();
    HwDiv32_w14(ry << 8, dy);
    if (xDot >= 0x8000 || xDot < -0x8000) {
        OS_RestoreInterrupts(irq);
        return 1;
    }
    cal->xDot = (s16)xDot;
    x0 = (s16)((((rx1 + rx2) << 8) - (dx1 + dx2) * cal->xDot) >> 7);
    if (x0 >= 0x8000 || x0 < -0x8000) {
        OS_RestoreInterrupts(irq);
        return 1;
    }
    cal->x0 = (s16)x0;
    yDot = HwDivResult32_w14();
    OS_RestoreInterrupts(irq);
    if (yDot >= 0x8000 || yDot < -0x8000) {
        return 1;
    }
    cal->yDot = (s16)yDot;
    y0 = (s16)((((ry1 + ry2) << 8) - (dy1 + dy2) * cal->yDot) >> 7);
    if (y0 >= 0x8000 || y0 < -0x8000) {
        return 1;
    }
    cal->y0 = (s16)y0;
    return 0;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 size;
    u8 f2;
    u8 f3;
    u32 tab[1];
} UnkQueue_0208cb98;

extern s32 OS_DisableIrqMask(s32 v);
extern void OS_EnableIrqMask(s32 v);
extern s32 FX_ModS32(s32 a, s32 b);

u32 DWCUtilStack_Pop(UnkQueue_0208cb98 *q) {
    u32 ret = 0;
    s32 saved = OS_DisableIrqMask(1);
    if (q->f2 != q->f3) {
        q->f3 = FX_ModS32(q->f3 + q->size - 1, q->size);
        ret = q->tab[*(volatile u8 *)&q->f3];
    }
    OS_EnableIrqMask(saved);
    return ret;
}

#pragma thumb reset

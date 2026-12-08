#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 size;
    u8 f2;
    u8 f3;
    u32 tab[1];
} UnkQueue_0208cb98;

extern s32 func_020d64c0(s32 v);
extern void func_020d649c(s32 v);
extern s32 func_020cda84(s32 a, s32 b);

u32 func_0208cb98(UnkQueue_0208cb98 *q) {
    u32 ret = 0;
    s32 saved = func_020d64c0(1);
    if (q->f2 != q->f3) {
        q->f3 = func_020cda84(q->f3 + q->size - 1, q->size);
        ret = q->tab[*(volatile u8 *)&q->f3];
    }
    func_020d649c(saved);
    return ret;
}

#pragma thumb reset

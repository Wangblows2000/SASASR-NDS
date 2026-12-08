#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u8 f2;
    u8 count;
    u32 tab[1];
} UnkQueue_0208cb28;

extern UnkQueue_0208cb28 *func_0208cb0c(s32 n, u32 start, u32 step);

UnkQueue_0208cb28 *func_0208cb28(s32 n, u32 start, u32 step) {
    UnkQueue_0208cb28 *q = func_0208cb0c(n, start, step);
    s32 i;
    for (i = 0; i < n; i++) {
        q->tab[i] = start;
        start += step;
    }
    q->count = n;
    return q;
}

#pragma thumb reset

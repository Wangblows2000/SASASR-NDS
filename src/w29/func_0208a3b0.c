#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad;
} UnkHalf_w29;

extern u8 data_020fde34[][2];
extern u8 data_020fde20[][2];
extern UnkHalf_w29 data_020fde9a[][2];
extern UnkHalf_w29 data_020fde9c[][2];
u32 func_0208c84c(u32 h, s32 a);
void func_0208ca74(s32 a, s32 b, u32 c);
void func_0208c940(u32 h, s32 a, s32 b, s32 c);
void func_0208c9d8(u32 h, s32 a, s32 b);

void func_0208a3b0(s32 i) {
    s32 k;
    func_0208ca74(0, data_020fde34[data_02120378->f1c][i] + 1, func_0208c84c(data_02120378->f8[i], 0));
    k = data_020fde20[data_02120378->f1c][i];
    func_0208c940(data_02120378->f8[i], -1, data_020fde9a[data_02120378->f1c][k].v,
                  data_020fde9c[data_02120378->f1c][k].v);
    func_0208c9d8(data_02120378->f8[i], -1, 0);
}

#pragma thumb reset

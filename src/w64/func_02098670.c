#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ed5c[];
extern s32 data_020fdf1c[];
u8 *func_020996c0(void);
s32 func_020b3270(u32);
u32 func_020b3264(u32, s32);
s32 func_020b28fc(u32, void *, s32);
u32 func_0208f65c(u32);
void func_020b28a0(u32, void *, u32);
void func_020b327c(u32, u32, void *, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

void func_02098670(void) {
    u32 acc[6];
    s32 max = 0;
    s32 sum = 0;
    s32 i;
    u32 rnd;
    if (func_020b3270(F32(0x5e0)) > 1) {
        for (i = 0; i < func_020b3270(F32(0x5e0)); i++) {
            s32 v = func_020b28fc(func_020b3264(F32(0x5e0), i), data_0210ed5c, -1);
            if (v > max) {
                max = v;
            }
            sum += data_020fdf1c[i];
        }
        rnd = func_0208f65c(100);
        for (i = 0; i < func_020b3270(F32(0x5e0)); i++) {
            if (i == func_020b3270(F32(0x5e0)) - 1) {
                break;
            }
            acc[i] = (i > 0 ? acc[i - 1] : 0) + data_020fdf1c[i] * 100 / sum;
            if (rnd < acc[i]) {
                break;
            }
        }
        if (max < 0x7fffffff) {
            max++;
        }
        func_020b28a0(func_020b3264(F32(0x5e0), i), data_0210ed5c, max);
        func_020b327c(F32(0x5e0), 0, data_0210ed5c, 0);
    }
}

#pragma thumb reset

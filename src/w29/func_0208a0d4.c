#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

typedef struct {
    u16 a;
    u16 b;
} UnkPair2_w29;

extern UnkPair2_w29 data_020fde6c[];
void func_0208ca1c(u32 h, s32 a, s32 *y, s32 *x);
void func_0208a254(s32 x);
u32 func_0208e360(s32 a, void (*cb)(void *), s32 b, s32 c);
void func_0208e3c8(s32 a, void *task);
void func_0208a214(void *task);
void func_0208a148(void *task);

void func_0208a0d4(void *task) {
    s32 y;
    s32 x;
    u16 lim;
    func_0208ca1c(data_02120378->f0, 0, &y, &x);
    x -= 12;
    lim = data_020fde6c[data_02120378->f1c].a;
    if (x > lim) {
        func_0208a254(x);
        return;
    }
    func_0208a254(lim);
    if (data_02120378->f1c == 5) {
        data_02120378->f14 = func_0208e360(0, func_0208a214, 0, 0x78);
    } else {
        data_02120378->f14 = func_0208e360(0, func_0208a148, 0, 0x78);
    }
    func_0208e3c8(1, task);
}

#pragma thumb reset

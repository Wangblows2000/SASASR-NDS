#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

s32 func_0208b2fc(void);
void func_0208b658(s32 a, u16 b, u16 c);
void func_0208c128(u16 a, u16 b, void *src);
void func_0208c220(void);
u16 func_0208c2dc(void);

#define W data_02120388
#define F200(w) (*(u16 *)((u8 *)(w) + 0x200))

void func_0208bf58(void) {
    switch (func_0208b2fc()) {
    case 1:
        func_0208b658(4, (u16)(W->f648 + 1), W->f64a);
        return;
    case 4:
    case 5:
    case 6:
        func_0208c128(0, F200(W), (u8 *)W->faa4 + (F200(W) % 16) * 64);
        func_0208c220();
        if (W->fa90 == 0x1b) {
            return;
        }
        if (W->f204 > 0x1e0) {
            W->fa90 = 0x1b;
            return;
        }
        if (func_0208c2dc() == 0x10 || func_0208c2dc() == 0x20) {
            func_0208c2dc();
            W->fa90 = 10;
        } else if (func_0208c2dc() == 0x40) {
            W->fa90 = 11;
        } else if (func_0208c2dc() == 0xff) {
            W->fa90 = 0x1b;
        } else if (func_0208c2dc() == 0x50) {
            W->fa90 = 0x15;
        } else if (func_0208c2dc() == 0x60) {
            W->fa90 = 0x18;
        } else if (func_0208c2dc() == 0x70) {
            W->fa90 = 0x1b;
        } else if (func_0208c2dc() == 0) {
            W->fa90 = 8;
        } else if (func_0208c2dc() == 0xbd) {
            W->fa90 = 9;
        } else {
            W->fa90 = 0x1f;
        }
        return;
    }
}

#pragma thumb reset

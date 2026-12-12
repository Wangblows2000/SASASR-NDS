#include <nitro/types.h>
#include "w63/work.h"

#pragma thumb on

void func_020d5208(const void *src, void *dst, u32 size);
s32 func_0208b2fc(void);
BOOL func_0208b75c(UnkWork63_02120388 *w);
s32 func_0208b2ec(void);
void *func_0208b73c(u16 i);

void func_0208c128(u16 a, u16 b, void *src) {
    u16 i;
    if (data_02120388->fa93 == 1) {
        *(u16 *)data_02120388->fab0 = a;
        ((u16 *)data_02120388->fab0)[1] = b;
        func_020d5208(src, data_02120388->fab0 + 4, 0x40);
    } else {
        data_02120388->f204++;
        *(u16 *)data_02120388->fab0 = 0xbc;
        data_02120388->fab0[4] = data_02120388->fa92;
    }
    if (func_0208b2fc() == 5) {
        if (!func_0208b75c(data_02120388)) {
            data_02120388->f204 += 4;
            return;
        }
        if (data_02120388->fa93 == 0) {
            data_02120388->f204++;
        } else {
            data_02120388->f204 = 0;
            if (func_0208b2ec() != 3) {
                data_02120388->fa90 = 0x1b;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            void *p = func_0208b73c(i);
            if (p) {
                func_020d5208(p, data_02120388->f100[i], 0x44);
                data_02120388->f208[i] = 1;
            } else {
                data_02120388->f208[i] = 0;
            }
        }
    }
}

#pragma thumb reset

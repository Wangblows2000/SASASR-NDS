#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

s32 func_0208abc0(void);
BOOL func_0208abcc(s32 k);
void func_0208a618(void *p, u16 v);
BOOL func_0208a8c0(void);
void func_0208a900(void);
void func_0208a990(void);
s32 func_0208b2fc(void);
void func_0208b890(void);

void func_0208be1c(void) {
    switch (func_0208abc0()) {
    case 1:
        func_0208a618(data_02120388->fab4, data_02120388->f64a);
        return;
    case 2:
        if (func_0208abcc(2)) {
            data_02120388->fa90 = 5;
            return;
        }
        if (func_0208abcc(3) || func_0208abcc(4)) {
            data_02120388->fa90 = 6;
            return;
        }
        if (data_02120388->fa90 == 5 && !func_0208abcc(2)) {
            data_02120388->fa90 = 13;
        }
        return;
    case 3:
        if (func_0208a8c0()) {
            func_0208a900();
            return;
        }
        if ((u8)(data_02120388->fa90 + 250) <= 1 && !func_0208abcc(3)) {
            data_02120388->fa90 = 18;
        }
        return;
    case 5:
        data_02120388->fa90 = 7;
        return;
    case 7:
        func_0208a990();
        data_02120388->fa90 = 1;
        return;
    case 0:
        switch (func_0208b2fc()) {
        case 1:
            func_0208b890();
            return;
        case 0:
            data_02120388->fa90 = 0x1f;
            return;
        case 3:
            return;
        default:
            data_02120388->fa90 = 0x1f;
            return;
        }
    }
}

#pragma thumb reset

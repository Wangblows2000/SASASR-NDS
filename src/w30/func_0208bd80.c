#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern s32 func_0208b2fc(void);
extern BOOL func_0208b308(void);
extern u16 func_0208b4b0(void);
extern void func_0208b7c8(void);
extern void func_020d86f4(void);

void func_0208bd80(void) {
    switch (func_0208b2fc()) {
    case 1:
        func_0208b308();
        break;
    case 7:
        data_02120388->f64a = func_0208b4b0();
        data_02120388->fa98 = 0;
        data_02120388->fa90 = 3;
        break;
    case 0:
        data_02120388->fa98 = 0;
        data_02120388->fa90 = 3;
        break;
    case 9:
        func_0208b7c8();
        break;
    case 3:
        break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 8:
    default:
        func_020d86f4();
        break;
    }
}

#pragma thumb reset

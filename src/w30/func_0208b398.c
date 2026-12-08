#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern u16 func_020de874(void);
extern void func_0208b408(void *arg);
extern s32 func_0208b49c(void (*cb)(void *), u16 ch);

u16 func_0208b398(u16 ch) {
    u16 allowed = func_020de874();
    if (allowed == 0x8000) {
        func_0208ad94(3);
        func_0208ad44(9);
        return 3;
    }
    if (allowed == 0) {
        func_0208ad94(0x16);
        func_0208ad44(9);
        return 0x18;
    }
    while (!((1 << (ch - 1)) & allowed)) {
        ch++;
        if (ch > 16) {
            return 0x18;
        }
    }
    return func_0208b49c(func_0208b408, ch);
}

#pragma thumb reset

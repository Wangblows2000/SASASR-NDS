#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern void func_0208b2e0(u32 v);
extern u16 func_020dea4c(void);
extern void func_020d5208(const void *src, void *dst, u32 size);

void func_0208ba1c(void) {
    func_0208b2e0(data_02120388->fac8);
    data_02120388->fa90 = 1;
    data_02120388->f648 = func_020dea4c();
    func_020d5208(data_02120388->faa4, data_02120388->fa50, 0x40);
    data_02120388->fa93 = 0;
    data_02120388->f204 = 0;
    data_02120388->f648++;
}

#pragma thumb reset

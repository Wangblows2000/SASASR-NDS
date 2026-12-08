#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u64 func_020d7dd8(void);

void func_02097d2c(void) {
    u64 t;
    func_020996c0()->unk62E = 0;
    t = func_020d7dd8();
    func_020996c0()->unk670 = t;
}

#pragma thumb reset

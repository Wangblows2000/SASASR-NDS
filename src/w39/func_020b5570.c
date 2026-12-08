#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

u32 func_020b5468(void);

u16 func_020b5570(int base) {
    int i;
    for (i = 0; i < 13; i++) {
        int ch = (base + i) % 13;
        if ((data_02121b7c.ctx->f12d4 & (1 << (ch + 1))) && (func_020b5468() & (1 << ch))) {
            break;
        }
    }
    return (base + i) % 13 + 1;
}

#pragma thumb reset

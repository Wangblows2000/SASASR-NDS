#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

extern u8 data_020fdab3[];

#define REG_BG0OFS (*(vu32 *)0x04000010)
#define REG_BG2OFS (*(vu32 *)0x04000018)

void func_020850e4(void) {
    s32 q;
    s32 r;
    if (data_0212030c.f8->f44 != 0) {
        q = func_020cda5c(data_0212030c.f4, 0x1d);
        r = func_020cda84(data_0212030c.f4, 0x1d) - 0x33;
        REG_BG0OFS = (r << 16) & 0x1ff0000;
        REG_BG2OFS = ((r + data_020fdab3[q]) << 16) & 0x1ff0000;
        data_0212030c.f8->f44 = 0;
    }
}

#pragma thumb reset

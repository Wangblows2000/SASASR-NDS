#include <nitro/types.h>

typedef struct UnkDate_020dea4c {
    u32 year;   /* 0x0 */
    u32 month;  /* 0x4 */
    u32 day;    /* 0x8 */
} UnkDate_020dea4c;

extern u32 data_02113d14;
void func_020d89f8(void);
s32 func_020d8af0(UnkDate_020dea4c *d);

#pragma thumb on

u16 func_020dea4c(void) {
    UnkDate_020dea4c d;
    if (data_02113d14 == 0x10000) {
        func_020d89f8();
        if (func_020d8af0(&d) == 0) {
            data_02113d14 = (u16)(d.day + (d.month << 8));
        }
    }
    data_02113d14 = (u16)(data_02113d14 + 1);
    return (u16)data_02113d14;
}

#pragma thumb reset

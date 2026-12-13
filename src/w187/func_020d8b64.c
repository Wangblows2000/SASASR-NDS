#include <nitro/types.h>
#include "w187/rtc.h"

s32 func_020d8b14(u32 a, u32 b, u32 c, u32 d);
void func_020d8e90(void);
void func_020d8e9c(void);

#pragma thumb on
s32 func_020d8b64(u32 a, u32 b) {
    data_02129b20.x24 = func_020d8b14(a, b, (u32)func_020d8e90, 0);
    if (data_02129b20.x24 == 0) {
        func_020d8e9c();
    }
    return data_02129b20.x24;
}
#pragma thumb reset

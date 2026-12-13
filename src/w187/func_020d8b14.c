#include <nitro/types.h>
#include "w187/rtc.h"

BOOL func_020d8eb4(void);

#pragma thumb on
s32 func_020d8b14(u32 a, u32 b, u32 c, u32 d) {
    u32 e = func_020d83fc();
    if (data_02129b20.busy) {
        func_020d8410(e);
        return 1;
    }
    data_02129b20.busy = 1;
    func_020d8410(e);
    data_02129b20.x18 = 2;
    data_02129b20.x1c = 0;
    data_02129b20.xc = a;
    data_02129b20.x10 = b;
    data_02129b20.x8 = c;
    data_02129b20.x14 = d;
    if (func_020d8eb4()) {
        return 0;
    }
    data_02129b20.busy = 0;
    return 3;
}
#pragma thumb reset

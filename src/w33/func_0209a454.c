#include <nitro/types.h>

#pragma thumb on

s32 func_02099778(void);

s32 func_0209a454(s32 type) {
    s32 n;
    switch (type) {
    case 2:
        return 0x24;
    case 3:
        return 0xc;
    case 4:
        n = func_02099778() - 1;
        if (n == 0) {
            return 0x10;
        }
        return n * 0x18 + 0x10;
    }
    return 8;
}

#pragma thumb reset

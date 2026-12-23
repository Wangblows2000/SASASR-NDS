#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetFatalErrorCode(s32 k) {
    switch (k) {
    case 1:
        return -9;
    case 0:
        return -10;
    case 2:
        return -8;
    case 3:
        return -7;
    }
    return 0;
}

#pragma thumb reset

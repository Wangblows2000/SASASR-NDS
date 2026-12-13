#include <nitro/types.h>

#pragma thumb on

s32 func_0209be58(s32 sock, s32 *rd, s32 *wr, s32 *ex);

s32 func_0209bfd0(s32 sock) {
    s32 wr = 0;
    if (func_0209be58(sock, 0, &wr, 0) == 1) {
        return wr;
    }
    return 0;
}

#pragma thumb reset

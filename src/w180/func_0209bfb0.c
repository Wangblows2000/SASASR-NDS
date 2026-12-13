#include <nitro/types.h>

#pragma thumb on

s32 func_0209be58(s32 sock, s32 *rd, s32 *wr, s32 *ex);

s32 func_0209bfb0(s32 sock) {
    s32 rd = 0;
    if (func_0209be58(sock, &rd, 0, 0) == 1) {
        return rd;
    }
    return 0;
}

#pragma thumb reset

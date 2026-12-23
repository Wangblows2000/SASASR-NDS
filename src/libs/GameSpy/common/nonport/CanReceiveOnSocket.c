#include <nitro/types.h>

#pragma thumb on

s32 GSISocketSelect(s32 sock, s32 *rd, s32 *wr, s32 *ex);

s32 CanReceiveOnSocket(s32 sock) {
    s32 rd = 0;
    if (GSISocketSelect(sock, &rd, 0, 0) == 1) {
        return rd;
    }
    return 0;
}

#pragma thumb reset

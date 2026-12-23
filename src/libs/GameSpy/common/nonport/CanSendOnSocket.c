#include <nitro/types.h>

#pragma thumb on

s32 GSISocketSelect(s32 sock, s32 *rd, s32 *wr, s32 *ex);

s32 CanSendOnSocket(s32 sock) {
    s32 wr = 0;
    if (GSISocketSelect(sock, 0, &wr, 0) == 1) {
        return wr;
    }
    return 0;
}

#pragma thumb reset

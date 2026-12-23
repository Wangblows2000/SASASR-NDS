#include <nitro/types.h>

#pragma thumb on

u8 DWC_GetFriendStatusSC(u32, u8 *, u8 *, char *);
u32 strlen(const char *);
s32 DWC_Base64Decode(const char *, u32, u32, s32);

u8 DWC_GetFriendStatusDataSC(u32 a0, u8 *a1, u8 *a2, u32 a3, s32 *out) {
    char buf[0x100];
    u8 r = DWC_GetFriendStatusSC(a0, a1, a2, buf);
    if (r == 0) {
        *out = -1;
        return r;
    }
    *out = DWC_Base64Decode(buf, strlen(buf), 0, 0);
    if (a3 == 0 || *out == -1) {
        return r;
    }
    DWC_Base64Decode(buf, strlen(buf), a3, *out);
    return r;
}

#pragma thumb reset

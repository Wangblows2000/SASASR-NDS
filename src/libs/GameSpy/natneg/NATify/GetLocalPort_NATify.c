#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 len; u8 family; u16 port; u32 addr; } UnkStruct_020af3b4;

s32 getsockname(s32, UnkStruct_020af3b4 *, s32 *);

u16 GetLocalPort_NATify(s32 sock) {
    UnkStruct_020af3b4 sa;
    s32 len = 8;
    if (getsockname(sock, &sa, &len) == -1) return 0;
    return sa.port;
}

#pragma thumb reset

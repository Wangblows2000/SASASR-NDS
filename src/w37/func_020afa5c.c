#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 len; u8 family; u16 port; u32 addr; } UnkStruct_020afa5c;

s32 func_0209be18(s32, UnkStruct_020afa5c *, s32 *);

u16 func_020afa5c(s32 sock) {
    UnkStruct_020afa5c sa;
    s32 len = 8;
    if (func_0209be18(sock, &sa, &len) == -1) return 0;
    return sa.port;
}

#pragma thumb reset

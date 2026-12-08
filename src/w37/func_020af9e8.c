#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 len; u8 family; u16 port; u32 addr; } UnkStruct_020af9e8;

s32 func_0209bdd8(s32, const void *, s32, s32, UnkStruct_020af9e8 *, s32);

s32 func_020af9e8(s32 sock, u32 addr, s32 port, const void *data, s32 len) {
    UnkStruct_020af9e8 sa;
    sa.family = 2;
    sa.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    sa.addr = addr;
    return func_0209bdd8(sock, data, len, 0, &sa, 8);
}

#pragma thumb reset

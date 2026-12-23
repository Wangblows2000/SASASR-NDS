#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; u8 pad10[0x9c - 0x10]; s32 list9c; } UnkStruct_020ad8c4;

s32 ArrayLength(s32);
BOOL gti2ReceiveFilterCallback(UnkStruct_020ad8c4 *, s32, s32, s32, s32);
BOOL gti2ReceivedCallback(UnkStruct_020ad8c4 *, s32, s32, s32);

BOOL gti2HandleAppUnreliable(UnkStruct_020ad8c4 *o, s32 a1, s32 a2) {
    if (o->state != 5 && o->state != 6) return TRUE;
    if (ArrayLength(o->list9c) != 0) {
        return gti2ReceiveFilterCallback(o, 0, a1, a2, 0) ? TRUE : FALSE;
    }
    return gti2ReceivedCallback(o, a1, a2, 0) ? TRUE : FALSE;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; u8 pad10[0x9c - 0x10]; s32 list9c; } UnkStruct_020ad91c;

s32 ArrayLength(s32);
BOOL gti2ConnectionCommunicationError(UnkStruct_020ad91c *);
BOOL gti2ReceiveFilterCallback(UnkStruct_020ad91c *, s32, s32, s32, s32);
BOOL gti2ReceivedCallback(UnkStruct_020ad91c *, s32, s32, s32);

BOOL gti2HandleAppReliable(UnkStruct_020ad91c *o, s32 a1, s32 a2) {
    if (o->state != 5 && o->state != 6) {
        if (!gti2ConnectionCommunicationError(o)) return FALSE;
    } else if (ArrayLength(o->list9c) != 0) {
        BOOL r = TRUE;
        if (!gti2ReceiveFilterCallback(o, 0, a1, a2, r)) r = FALSE;
        return r;
    } else {
        if (!gti2ReceivedCallback(o, a1, a2, 1)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

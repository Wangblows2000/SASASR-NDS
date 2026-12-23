#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x66]; u16 seq; } UnkStruct_020adbec;

BOOL gti2HandleAppReliable(UnkStruct_020adbec *, const u8 *, s32);
BOOL gti2HandleClientChallenge(UnkStruct_020adbec *, const u8 *, s32);
BOOL gti2HandleServerChallenge(UnkStruct_020adbec *, const u8 *, s32);
BOOL gti2HandleClientResponse(UnkStruct_020adbec *, const u8 *, s32);
BOOL gti2HandleAccept(UnkStruct_020adbec *);
BOOL gti2HandleReject(UnkStruct_020adbec *, const u8 *, s32);
BOOL gti2HandleClose(UnkStruct_020adbec *);

BOOL gti2DeliverReliableMessage(UnkStruct_020adbec *o, s32 type, const u8 *data, s32 len) {
    o->seq++;
    if (type == 0) {
        if (!gti2HandleAppReliable(o, data, len)) return FALSE;
    } else if (type == 1) {
        if (!gti2HandleClientChallenge(o, data, len)) return FALSE;
    } else if (type == 2) {
        if (!gti2HandleServerChallenge(o, data, len)) return FALSE;
    } else if (type == 3) {
        if (!gti2HandleClientResponse(o, data, len)) return FALSE;
    } else if (type == 4) {
        if (!gti2HandleAccept(o)) return FALSE;
    } else if (type == 5) {
        if (!gti2HandleReject(o, data, len)) return FALSE;
    } else if (type == 6) {
        if (!gti2HandleClose(o)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

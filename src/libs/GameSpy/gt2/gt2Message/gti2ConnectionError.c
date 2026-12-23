#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; s32 unk10; s32 unk14; } UnkStruct_020ad7a8;

void gti2ConnectionClosed(UnkStruct_020ad7a8 *);
BOOL gti2ConnectedCallback(UnkStruct_020ad7a8 *, s32, s32, s32);
BOOL gti2ClosedCallback(UnkStruct_020ad7a8 *, s32);

BOOL gti2ConnectionError(UnkStruct_020ad7a8 *o, s32 reason, s32 a2) {
    if (o->state < 5) {
        if (o->unk10 != 0) {
            gti2ConnectionClosed(o);
            if (!gti2ConnectedCallback(o, reason, 0, 0)) return FALSE;
        } else {
            if (o->state == 4) o->unk14 = 1;
            gti2ConnectionClosed(o);
        }
    } else if (o->state != 7) {
        gti2ConnectionClosed(o);
        if (!gti2ClosedCallback(o, a2)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

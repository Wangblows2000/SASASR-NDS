#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; } UnkStruct_020ad434;

void gti2ConnectionClosed(UnkStruct_020ad434 *);
void gti2SendClosed(UnkStruct_020ad434 *);
void gti2ClosedCallback(UnkStruct_020ad434 *, s32);
void gti2FreeSocketConnection(UnkStruct_020ad434 *);
void gti2SendClose(UnkStruct_020ad434 *);

void gti2CloseConnection(UnkStruct_020ad434 *o, BOOL now) {
    if (now) {
        if (o->state < 7) {
            gti2ConnectionClosed(o);
            gti2SendClosed(o);
            gti2ClosedCallback(o, 0);
            gti2FreeSocketConnection(o);
        }
    } else {
        o->state = 6;
        gti2SendClose(o);
    }
}

#pragma thumb reset

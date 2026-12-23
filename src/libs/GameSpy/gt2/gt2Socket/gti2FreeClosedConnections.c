#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020af148_conn UnkStruct_020af148_conn;
typedef struct { u8 pad0[0x10]; s32 list; } UnkStruct_020af148;

s32 ArrayLength(s32);
UnkStruct_020af148_conn **ArrayNth(s32, s32);
void gti2FreeSocketConnection(UnkStruct_020af148_conn *);

void gti2FreeClosedConnections(UnkStruct_020af148 *c) {
    s32 i;
    for (i = ArrayLength(c->list) - 1; i >= 0; i--) {
        gti2FreeSocketConnection(*ArrayNth(c->list, i));
    }
}

#pragma thumb reset

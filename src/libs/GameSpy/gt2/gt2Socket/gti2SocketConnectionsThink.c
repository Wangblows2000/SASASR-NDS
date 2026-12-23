#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 table; } UnkStruct_020af11c;

s32 current_time(void);
void gti2SocketConnectionsThinkMap(void);
void *TableMapSafe2(s32, void (*)(void), void *);

BOOL gti2SocketConnectionsThink(UnkStruct_020af11c *c) {
    s32 now = current_time();
    if (TableMapSafe2(c->table, gti2SocketConnectionsThinkMap, &now) == NULL) return TRUE;
    return FALSE;
}

#pragma thumb reset

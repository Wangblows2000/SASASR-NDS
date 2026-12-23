#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 id; u16 port; u8 pad6[0xa0 - 6]; } UnkStruct_020aec04_conn;
typedef struct { u8 pad0[0xc]; s32 table; } UnkStruct_020aec04;

UnkStruct_020aec04_conn **TableLookup(s32, void *);

UnkStruct_020aec04_conn *gti2SocketFindConnection(UnkStruct_020aec04 *c, s32 id, u16 port) {
    UnkStruct_020aec04_conn key;
    UnkStruct_020aec04_conn *pk;
    UnkStruct_020aec04_conn **r;
    key.id = id;
    key.port = port;
    pk = &key;
    r = TableLookup(c->table, &pk);
    if (r != NULL) return *r;
    return NULL;
}

#pragma thumb reset

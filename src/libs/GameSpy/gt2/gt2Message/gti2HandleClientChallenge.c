#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0x20]; } UnkStruct_020ad97c_k;
typedef struct { u8 pad0[0xc]; s32 state; u8 pad10[0x68 - 0x10]; UnkStruct_020ad97c_k key; } UnkStruct_020ad97c;

BOOL gti2ConnectionCommunicationError(UnkStruct_020ad97c *);
void gti2GetResponse(UnkStruct_020ad97c_k *, const void *);
void gti2GetChallenge(UnkStruct_020ad97c_k *);
BOOL gti2SendServerChallenge(UnkStruct_020ad97c *, UnkStruct_020ad97c_k *, UnkStruct_020ad97c_k *);

BOOL gti2HandleClientChallenge(UnkStruct_020ad97c *o, const u8 *data, s32 len) {
    UnkStruct_020ad97c_k peer;
    UnkStruct_020ad97c_k mine;
    if (o->state != 2) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    if (len < 0x20) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    gti2GetResponse(&peer, data);
    gti2GetChallenge(&mine);
    gti2GetResponse(&o->key, &mine);
    if (!gti2SendServerChallenge(o, &peer, &mine)) return FALSE;
    o->state = 3;
    return TRUE;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0x20]; } UnkStruct_020ad9ec_k;
typedef struct {
    u8 pad0[0xc];
    s32 state;
    u8 pad10[0x38 - 0x10];
    void *buf;    /* 0x38 */
    s32 bufLen;   /* 0x3c */
    u8 pad40[0x68 - 0x40];
    UnkStruct_020ad9ec_k key;
} UnkStruct_020ad9ec;

BOOL gti2ConnectionCommunicationError(UnkStruct_020ad9ec *);
BOOL gti2CheckResponse(const u8 *, UnkStruct_020ad9ec_k *);
void gti2GetResponse(UnkStruct_020ad9ec_k *, const void *);
BOOL gti2SendClientResponse(UnkStruct_020ad9ec *, UnkStruct_020ad9ec_k *, void *, s32);
void gsifree(void *);

BOOL gti2HandleServerChallenge(UnkStruct_020ad9ec *o, const u8 *data, s32 len) {
    UnkStruct_020ad9ec_k k;
    if (o->state != 0) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    if (len < 0x40) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    if (!gti2CheckResponse(data, &o->key)) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    gti2GetResponse(&k, data + 0x20);
    if (!gti2SendClientResponse(o, &k, o->buf, o->bufLen)) return FALSE;
    if (o->buf != NULL) {
        gsifree(o->buf);
        o->buf = NULL;
    }
    o->state = 1;
    return TRUE;
}

#pragma thumb reset

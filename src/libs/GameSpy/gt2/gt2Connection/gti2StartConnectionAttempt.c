#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct { void *f[4]; } UnkStruct_020ad1ec_cbs;
typedef struct { u8 b[0x20]; } UnkStruct_020ad1ec_loc;

void gti2MessageCheck(void *, s32 *);
void *gsimalloc(s32);
void memcpy(void *, void *, s32);
void gti2GetChallenge(UnkStruct_020ad1ec_loc *);
void gti2GetResponse(void *, UnkStruct_020ad1ec_loc *);
void gti2SendClientChallenge(W37Ctx *, UnkStruct_020ad1ec_loc *);

BOOL gti2StartConnectionAttempt(W37Ctx *c, void *src, s32 len, UnkStruct_020ad1ec_cbs *cbs) {
    UnkStruct_020ad1ec_loc loc;
    gti2MessageCheck(&src, &len);
    if (len > 0) {
        c->buf = gsimalloc(len);
        if (c->buf == NULL) return TRUE;
        memcpy(c->buf, src, len);
        c->bufLen = len;
    }
    if (cbs != NULL) {
        *(UnkStruct_020ad1ec_cbs *)&c->cb28 = *cbs;
    }
    gti2GetChallenge(&loc);
    gti2GetResponse((u8 *)c + 0x68, &loc);
    gti2SendClientChallenge(c, &loc);
    c->unkc = 0;
    return FALSE;
}

#pragma thumb reset

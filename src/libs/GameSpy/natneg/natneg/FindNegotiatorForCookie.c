#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[8]; s32 key; } UnkStruct_020af8ec;

extern s32 sStatics_natneg;
s32 ArrayLength(s32);
UnkStruct_020af8ec *ArrayNth(s32, s32);

UnkStruct_020af8ec *FindNegotiatorForCookie(s32 key) {
    s32 i;
    UnkStruct_020af8ec *e;
    if (sStatics_natneg == 0) return NULL;
    for (i = 0; i < ArrayLength(sStatics_natneg); i++) {
        e = ArrayNth(sStatics_natneg, i);
        if (e->key == key) return e;
    }
    return NULL;
}

#pragma thumb reset

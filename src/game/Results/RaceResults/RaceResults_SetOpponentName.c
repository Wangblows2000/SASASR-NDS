#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[0x14];
} UnkBlob_020208a0;

typedef struct {
    u8 pad0[0x350];
    UnkBlob_020208a0 blob;
    u16 f364;
} UnkStruct_020208a0;

void RaceResults_SetOpponentName(UnkStruct_020208a0 *p, UnkBlob_020208a0 *src) {
    p->blob = *src;
    p->f364 = 0;
}

#pragma thumb reset

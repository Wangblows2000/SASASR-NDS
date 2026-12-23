#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203e820;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} UnkRes_0203e820;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkRes_0203e820 *f10;
    u8 f14[0x24];
    s32 f38;
    s32 f3c;
    s32 f40;
    u8 f44;
    u8 f45;
    u8 pad46[2];
    UnkKey_0203e820 f48;
    s32 f4c;
} UnkStruct_0203e820;

BOOL NNS_G2dFindBinaryBlock(void *, u32);
void NNS_G2dInitImageProxy(void *);
void NNS_G2dGetUnpackedCharacterData(void *, UnkRes_0203e820 **);
void NNS_G2dGetUnpackedBGCharacterData(void *, UnkRes_0203e820 **);
void DC_FlushRange(s32, s32);

UnkStruct_0203e820 *CharInfo_ctor(UnkStruct_0203e820 *p, void *b, s32 c, UnkKey_0203e820 k) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = NULL;
    p->f38 = 0x1000000;
    p->f3c = 0x1000000;
    p->f40 = c;
    p->f44 = 0;
    p->f45 = 0;
    p->f48 = k;
    p->f4c = 0;
    if (NNS_G2dFindBinaryBlock(b, 0x43504f53) == 0) {
        NNS_G2dInitImageProxy(p->f14);
        NNS_G2dGetUnpackedCharacterData(b, &p->f10);
    } else {
        NNS_G2dGetUnpackedBGCharacterData(b, &p->f10);
    }
    DC_FlushRange(p->f10->f14, p->f10->f10);
    return p;
}

#pragma thumb reset

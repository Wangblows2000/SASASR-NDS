#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
} UnkRes_0203fa28;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkRes_0203fa28 *f10;
    s32 f14;
    u8 f18[0x20];
    s32 f38;
    s32 f3c;
    u8 pad40[0xc];
    u8 f4c;
    u8 pad4d[3];
    s32 f50;
    s32 f54;
    u8 pad58[8];
    u8 f60;
    u8 pad61[3];
    s32 f64;
    s32 f68;
} UnkStruct_0203fa28;

void NNS_G2dGetUnpackedPaletteData(void *, UnkRes_0203fa28 **);
BOOL NNS_G2dGetUnpackedPaletteCompressInfo(void *, s32 *);
void NNS_G2dInitializePaletteTable(void *);
void NNS_G2dInitImagePaletteProxy(void *);

UnkStruct_0203fa28 *PaletteInfo_ctor(UnkStruct_0203fa28 *p, void *b, s32 c, s32 d, s32 e) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = NULL;
    p->f14 = 0;
    p->f4c = 0;
    p->f50 = c;
    p->f54 = d;
    p->f60 = 0;
    p->f64 = e;
    p->f68 = 0;
    NNS_G2dGetUnpackedPaletteData(b, &p->f10);
    if (!NNS_G2dGetUnpackedPaletteCompressInfo(b, &p->f14)) {
        p->f14 = 0;
    }
    NNS_G2dInitializePaletteTable(p->f18);
    NNS_G2dInitImagePaletteProxy(&p->f38);
    p->f3c = p->f10->f4;
    p->f38 = p->f10->f0;
    return p;
}

#pragma thumb reset

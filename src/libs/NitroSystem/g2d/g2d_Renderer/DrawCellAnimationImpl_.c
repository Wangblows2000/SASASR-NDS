#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02113a38 {
    u32 unk0;
    u32 palOverride;
} UnkStruct_02113a38;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    void *rnd;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_020c260c {
    u8 pad0[0x30];
    void *cell;
    u32 unk34;
    u32 pal;
    u32 unk3c;
    s32 sx;
    s32 sy;
    s16 x;
    s16 y;
    u16 rot;
    u16 flags;
} UnkStruct_020c260c;

extern UnkStruct_02113a38 firstSRTransformedMtxIdx_;
extern UnkStruct_0212513c currentMtxCachePos_;
extern s16 FX_SinCosTable_[];
void DrawCellImpl_(void *cell);
void NNS_G2dPushMtx(void);
BOOL NNS_G2dIsRndCoreFlipH(void *rnd);
BOOL NNS_G2dIsRndCoreFlipV(void *rnd);
void NNS_G2dTranslate(s32 x, s32 y, s32 z);
void NNS_G2dRotZ(s32 s, s32 c);
void NNS_G2dScale(s32 x, s32 y, s32 z);
void NNS_G2dPopMtx(u32 p);

static inline u32 HasPal(UnkStruct_020c260c *o) { return o->pal != 0xffffffff; }

static inline void DrawCell(UnkStruct_020c260c *o, void *cell) {
    if (HasPal(o)) {
        firstSRTransformedMtxIdx_.palOverride = o->pal;
        DrawCellImpl_(cell);
        firstSRTransformedMtxIdx_.palOverride = 0xffffffff;
    } else {
        DrawCellImpl_(cell);
    }
}

void DrawCellAnimationImpl_(UnkStruct_020c260c *o) {
    void *cell = o->cell;
    if (o->flags == 0) {
        DrawCell(o, cell);
        return;
    }
    NNS_G2dPushMtx();
    if (o->flags & 8) {
        s32 x;
        s32 y;
        y = o->y;
        x = o->x;
        if (NNS_G2dIsRndCoreFlipH(currentMtxCachePos_.rnd)) {
            x = -x;
        }
        if (NNS_G2dIsRndCoreFlipV(currentMtxCachePos_.rnd)) {
            y = -y;
        }
        NNS_G2dTranslate(x << 12, y << 12, 0);
    }
    if (o->flags & 4) {
        NNS_G2dRotZ(FX_SinCosTable_[(o->rot >> 4) * 2], FX_SinCosTable_[(o->rot >> 4) * 2 + 1]);
    }
    if (o->flags & 2) {
        NNS_G2dScale(o->sx, o->sy, 0x1000);
    }
    DrawCell(o, cell);
    NNS_G2dPopMtx(1);
}

#pragma thumb reset

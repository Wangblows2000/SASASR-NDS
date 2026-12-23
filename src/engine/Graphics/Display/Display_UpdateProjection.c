#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02039220 {
    u8 unk0[0x8];
    s32 fovy;       /* 0x08 */
    u8 unkC[0x18];
    s32 nearZ;      /* 0x24 */
    s32 farZ;       /* 0x28 */
} UnkStruct_02039220;

extern s16 FX_SinCosTable_[];
extern s32 kProjectionScaleW;
extern u8 data_027e00a4[];
typedef struct { u8 unk0[0x68]; u32 flags; } UnkStruct_027e011c;
extern UnkStruct_027e011c data_027e011c;
extern void MTX_PerspectiveW(s32 fsin, s32 fcos, s32 aspect, s32 n, s32 f, s32 scaleW, void *mtx);

void Display_UpdateProjection(UnkStruct_02039220 *self) {
    u16 idx = (u16)(((s64)self->fovy * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    MTX_PerspectiveW(FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], 0x1555, self->nearZ, self->farZ, kProjectionScaleW, data_027e00a4);
    data_027e011c.flags |= 1;
}

#pragma thumb reset

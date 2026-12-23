#include <nitro/types.h>

#pragma thumb on

#define REG_DB_DISPCNT (*(vu32 *)0x04001000)

typedef struct UnkStruct_02006ad4_Glob {
    u32 mode;
    fx32 m[4];
} UnkStruct_02006ad4_Glob;

typedef struct UnkStruct_02006ad4_State {
    u8 flag;
    u8 pad;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} UnkStruct_02006ad4_State;

typedef struct UnkStruct_02006ad4 {
    u8 unk0[0x24];
    u32 unk24;
} UnkStruct_02006ad4;

extern UnkStruct_02006ad4_Glob sMinimapBgLayer;
extern fx32 sMinimapBgMatrix[];
extern UnkStruct_02006ad4_State sMinimapBgScroll;

void BgScreen_UnloadVram(u32 a);
void BgScreen_Unload(u32 a);
void G2x_SetBGyAffine_(void *reg, fx32 *mtx, s32 a, s32 b, s32 c, s32 d);

static inline u32 GetPlane_02006ad4(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetPlane_02006ad4(u32 plane) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

UnkStruct_02006ad4 *MinimapBackground_dtor(UnkStruct_02006ad4 *self) {
    switch (sMinimapBgLayer.mode) {
    case 0:
    case 1:
        break;
    case 2:
        SetPlane_02006ad4(GetPlane_02006ad4() & ~4);
        break;
    case 3:
        SetPlane_02006ad4(GetPlane_02006ad4() & ~8);
        break;
    }
    BgScreen_UnloadVram(self->unk24);
    BgScreen_Unload(self->unk24);
    sMinimapBgLayer.m[0] = 0x1000;
    sMinimapBgLayer.m[1] = 0;
    sMinimapBgLayer.m[2] = 0;
    sMinimapBgLayer.m[3] = 0x1000;
    sMinimapBgScroll.unk2 = 0;
    sMinimapBgScroll.unk4 = 0;
    sMinimapBgScroll.unk6 = 0;
    sMinimapBgScroll.unk8 = 0;
    G2x_SetBGyAffine_((void *)0x04001020, sMinimapBgMatrix, 0, 0, 0, 0);
    sMinimapBgScroll.flag = 0;
    return self;
}

#pragma thumb reset

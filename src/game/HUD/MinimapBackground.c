#include <nitro/types.h>
#include "game/HUD/MinimapBackground.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/BgScreen.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_g2.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkStruct_02006a2c_Ctx UnkStruct_02006a2c_Ctx;
typedef struct UnkStruct_02006a2c_Entry UnkStruct_02006a2c_Entry;
typedef struct UnkStruct_02006a2c_Glob UnkStruct_02006a2c_Glob;
typedef struct UnkStruct_02006ad4_Glob UnkStruct_02006ad4_Glob;

struct UnkStruct_02006a2c_Glob {
    u32 unk0;
    fx32 m[4];
};

struct UnkStruct_02006a2c_Entry {
    u8 unk0[0x1c];
    u32 unk1C;
    u8 unk20[8];
};

struct UnkStruct_02006a2c_Ctx {
    s32 cur;
    u8 unk4[8];
    UnkStruct_02006a2c_Entry *entries;
};

struct UnkStruct_02006ad4_Glob {
    u32 mode;
    fx32 m[4];
};

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

MinimapBackground *MinimapBackground_ctor(MinimapBackground *self, u32 a, u32 b, u32 w, u16 h, u32 c) {
    (*(UnkStruct_02006a2c_Glob *)&sMinimapBgLayer).unk0 = b;
    {
        char buf[0x40] = {0};
        NameHash hash;
        u32 v = *(volatile u32 *)&(*(UnkStruct_02006a2c_Ctx * *)&gTrackTable)->entries[(*(UnkStruct_02006a2c_Ctx * *)&gTrackTable)->cur].unk1C;

        OS_SPrintf(buf, data_0210319c, a, v);
        hash.hash = NameHash_FromString(&hash, data_021031b0);
        self->screen = (BgScreen *)BgScreen_Load(buf, hash, 2);
    }
    self->centreX = w >> 1;
    self->centreY = (u32)h >> 1;
    self->cornerX = self->centreX - 0x80;
    self->cornerY = self->centreY - 0x60;
    self->scrollX = 0;
    self->scale2 = c;
    self->scale = c;
    self->scrollY = 0;
    self->matrix[0] = 0x1000;
    self->matrix[1] = 0;
    self->matrix[2] = 0;
    self->matrix[3] = 0x1000;
    (*(UnkStruct_02006a2c_Glob *)&sMinimapBgLayer).m[0] = 0x1000;
    (*(UnkStruct_02006a2c_Glob *)&sMinimapBgLayer).m[1] = 0;
    (*(UnkStruct_02006a2c_Glob *)&sMinimapBgLayer).m[2] = 0;
    (*(UnkStruct_02006a2c_Glob *)&sMinimapBgLayer).m[3] = 0x1000;
    (*(u8 *)&sMinimapBgScroll) = 0;
    return self;
}

#define REG_DB_DISPCNT (*(vu32 *)DSREG(0x04001000))

static inline u32 GetPlane_02006ad4(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetPlane_02006ad4(u32 plane) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

MinimapBackground *MinimapBackground_dtor(MinimapBackground *self) {
    switch ((*(UnkStruct_02006ad4_Glob *)&sMinimapBgLayer).mode) {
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
    BgScreen_UnloadVram((BgScreen *)(u32)self->screen);
    BgScreen_Unload((BgScreen *)(u32)self->screen);
    (*(UnkStruct_02006ad4_Glob *)&sMinimapBgLayer).m[0] = 0x1000;
    (*(UnkStruct_02006ad4_Glob *)&sMinimapBgLayer).m[1] = 0;
    (*(UnkStruct_02006ad4_Glob *)&sMinimapBgLayer).m[2] = 0;
    (*(UnkStruct_02006ad4_Glob *)&sMinimapBgLayer).m[3] = 0x1000;
    sMinimapBgScroll.centreX = 0;
    sMinimapBgScroll.centreY = 0;
    sMinimapBgScroll.cornerX = 0;
    sMinimapBgScroll.cornerY = 0;
    G2x_SetBGyAffine_((u32)DSREG(0x04001020), (const UnkMtx22_020ce454 *)sMinimapBgMatrix, 0, 0, 0, 0);
    sMinimapBgScroll.isDirty = 0;
    return self;
}

#pragma thumb reset

/* Sub-engine display registers (inline helpers in the style of the SDK headers). */
#define W1_REG_DB_DISPCNT (*(vu32 *)DSREG(0x04001000))
#define W1_REG_DB_BG2CNT (*(vu16 *)DSREG(0x0400100c))

#pragma thumb on
#pragma opt_propagation off
#pragma always_inline on
static inline void SetBG2Control(int screenSize, int screenBase, int charBase) {
    W1_REG_DB_BG2CNT = (u16)((W1_REG_DB_BG2CNT & 0x43) | (screenSize << 14) | (screenBase << 8) | (charBase << 2));
}
void MinimapBackground_LoadGraphics(MinimapBackground *self) {
    int screenBase = 3;
    int charBase = 0;
    SetBG2Control(1, screenBase, charBase);
    BgScreen_LoadVram((UnkStruct_0203d52c *)self->screen, sMinimapBgLayer);
}
#pragma thumb reset
#pragma opt_propagation reset
#pragma always_inline reset

/* Sub-engine display registers (inline helpers in the style of the SDK headers). */

static inline u32 W1_GXS_GetVisiblePlane(void) {
    return (W1_REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void W1_GXS_SetVisiblePlane(u32 plane) {
    W1_REG_DB_DISPCNT = (W1_REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

#pragma thumb on

void MinimapBackground_UnloadGraphics(MinimapBackground *self) {
    switch (sMinimapBgLayer) {
    case 0:
    case 1:
        break;
    case 2:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() & ~4);
        break;
    case 3:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() & ~8);
        break;
    }
    BgScreen_UnloadVram(self->screen);
}

#pragma thumb reset

/* Sub-engine display registers (inline helpers in the style of the SDK headers). */

#pragma thumb on

void MinimapBackground_Show(void) {
    switch (sMinimapBgLayer) {
    case 0:
    case 1:
        break;
    case 2:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() | 4);
        break;
    case 3:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() | 8);
        break;
    }
}

#pragma thumb reset

/* Sub-engine display registers (inline helpers in the style of the SDK headers). */

#pragma thumb on

void MinimapBackground_Hide(MinimapBackground *self) {
    switch (sMinimapBgLayer) {
    case 0:
    case 1:
        break;
    case 2:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() & ~4);
        break;
    case 3:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() & ~8);
        break;
    }
}

void MinimapBackground_SetScroll(MinimapBackground *self, s16 x, s16 y) {
    self->scrollX = x;
    self->scrollY = y;
    sMinimapBgScroll.centreX = self->centreX + self->scrollX;
    sMinimapBgScroll.centreY = self->centreY + self->scrollY;
    sMinimapBgScroll.cornerX = self->cornerX + self->scrollX;
    sMinimapBgScroll.cornerY = self->cornerY + self->scrollY;
    sMinimapBgScroll.isDirty = 1;
}

void MinimapBackground_VBlank(void) {
    if (sMinimapBgScroll.isDirty) {
        switch (sMinimapBgLayer) {
        case 0:
        case 1:
            break;
        case 2:
            G2x_SetBGyAffine_((u32)DSREG(0x04001020), (const UnkMtx22_020ce454 *)sMinimapBgMatrix, sMinimapBgScroll.centreX, sMinimapBgScroll.centreY, sMinimapBgScroll.cornerX, sMinimapBgScroll.cornerY);
            break;
        case 3:
            G2x_SetBGyAffine_((u32)DSREG(0x04001030), (const UnkMtx22_020ce454 *)sMinimapBgMatrix, sMinimapBgScroll.centreX, sMinimapBgScroll.centreY, sMinimapBgScroll.cornerX, sMinimapBgScroll.cornerY);
            break;
        }
        sMinimapBgScroll.isDirty = 0;
    }
}

#pragma thumb reset


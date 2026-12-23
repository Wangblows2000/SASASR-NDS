#include <nitro/types.h>
#include "base.h"

typedef struct Display Display;
typedef struct DisplayState DisplayState;
typedef struct UnkStruct_027e011c_02038c74 UnkStruct_027e011c_02038c74;

typedef s32 fx32;

struct Display {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 polygonId;  /* counter: 14 at the start of a frame, +1 for each translucent object, used modulo 3f */
    /* 008 */ fx32 fovy;  /* angle in radians; its sine and cosine go straight to the projection function, so it is half of the full angle */
    /* 00c */ u8 pad_c[0x8];
    /* 014 */ u8 unk_14;  /* read by Display_EndFrame in dual screen mode only */
    /* 015 */ u8 pad_15[0x3];
    /* 018 */ s32 vblankCount;  /* set to -1 by Display_EndFrame when unk_14 was set */
    /* 01c */ s64 frameTick;
    /* 024 */ fx32 nearClip;
    /* 028 */ fx32 farClip;
    /* 02c */ s32 polygonCount;  /* of the last frame */
    /* 030 */ s32 vertexCount;
};

struct DisplayState {
    /* 000 */ u8 dualScreen;  /* also the "UI active" flag of ScreenManager */
    /* 001 */ u8 isSwapped;  /* which screen shows the 3D engine */
    /* 002 */ u8 swapPending;
    /* 003 */ u8 pad_3[0x1];
    /* 004 */ u32 texVramUsed;  /* Display_AllocTexVram, limit 80000 */
};

struct UnkStruct_027e011c_02038c74 {
    u8 pad0[0x68];
    u32 f68;
};

extern DisplayState gDisplayState;
extern u16 sToonTable[];
extern u8 sShininessTable[];
extern s16 FX_SinCosTable_[];
extern fx32 kProjectionScaleW;
extern u8 data_027e00a4[];
extern UnkStruct_027e011c_02038c74 data_027e011c;
extern void *NNS_GfdDefaultFuncAllocTexVram;
extern void *NNS_GfdDefaultFuncFreeTexVram;

void Display_OnVBlank(void);
void Display_AllocTexVram(void);
void Display_FreeTexVram(void);
void GX_DispOff(void);
void GX_ResetBankForTex(void);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForOBJ(void);
void GX_ResetBankForBG(void);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void OS_SetIrqFunction(u32 mask, void (*fn)(void));
void OS_EnableIrqMask(u32 mask);
void GX_SetBankForTex(s32);
void GX_SetBankForTexPltt(s32);
void GX_SetBankForOBJ(s32);
void GX_SetGraphicsMode(s32, s32, s32);
void GX_SetBankForSubBG(s32);
void GX_SetBankForSubOBJ(s32);
void GXS_SetGraphicsMode(s32);
void G3X_SetToonTable(s32);
void G3X_SetFogTable(const u32 *);
void G3X_SetFog(s32, s32, s32, s32);
void G3X_SetClearColor(s32, s32, s32, s32, s32);
void G3X_SetDisp1DotDepth(s32);
double pow(double, double);
void G3_Shininess(const u8 *);
void GX_DispOn(void);
fx32 FX_Mul(fx32, fx32);
void MTX_PerspectiveW(fx32, fx32, fx32, fx32, fx32, fx32, void *);
s32 GX_GetSizeOfTexPltt(void);
void NNS_GfdInitFrmPlttVramManager(s32, s32);
s32 GX_GetSizeOfBG(void);
s32 GX_GetSizeOfSubBG(void);
s32 GX_GetSizeOfOBJ(void);
s32 GX_GetSizeOfSubOBJ(void);
void BgVram_Init(s32, s32);
void ObjVram_Init(s32, s32);
void PaletteSlots_Init(s32, s32);
void SpriteRenderer_Init(void);

#define REG_DISPCNT     (*(vu32 *)DSREG(0x04000000))
#define REG_BG0CNT      (*(vu16 *)DSREG(0x04000008))
#define REG_BG1CNT      (*(vu16 *)DSREG(0x0400000a))
#define REG_BG2CNT      (*(vu16 *)DSREG(0x0400000c))
#define REG_BG3CNT      (*(vu16 *)DSREG(0x0400000e))
#define REG_BLDCNT      (*(vu16 *)DSREG(0x04000050))
#define REG_DISP3DCNT   (*(vu16 *)DSREG(0x04000060))
#define REG_IME         (*(vu16 *)DSREG(0x04000208))
#define REG_POWCNT      (*(vu16 *)DSREG(0x04000304))
#define REG_FOG_COLOR   (*(vu32 *)DSREG(0x04000358))
#define REG_SWAP        (*(vu32 *)DSREG(0x04000540))
#define REG_VIEWPORT    (*(vu32 *)DSREG(0x04000580))
#define REG_DB_DISPCNT  (*(vu32 *)DSREG(0x04001000))
#define REG_DB_BG0CNT   (*(vu16 *)DSREG(0x04001008))
#define REG_DB_BG1CNT   (*(vu16 *)DSREG(0x0400100a))
#define REG_DB_BG2CNT   (*(vu16 *)DSREG(0x0400100c))
#define REG_DB_BG3CNT   (*(vu16 *)DSREG(0x0400100e))

#pragma thumb on

static inline u16 EnableIrq_02038c74(void)
{
    u16 prev = REG_IME;
    REG_IME = 1;
    return prev;
}

void Display_Reset(Display *o)
{
    u32 fog[8];
    s32 i;
    u16 idx;

    GX_DispOff();
    REG_DB_DISPCNT &= ~0x10000;
    gDisplayState.dualScreen = 0;
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForOBJ();
    GX_ResetBankForBG();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    OS_SetIrqFunction(1, Display_OnVBlank);
    OS_EnableIrqMask(1);
    EnableIrq_02038c74();
    GX_SetBankForTex(0xf);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForOBJ(0x60);
    GX_SetGraphicsMode(1, 0, 1);
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x1100;
    REG_BG0CNT = (u16)((REG_BG0CNT & ~3) | 2);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 1);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~3) | 3);
    REG_BG3CNT = (u16)((REG_BG3CNT & ~3) | 0);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    GXS_SetGraphicsMode(4);
    REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~0x3002) | 2);
    REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~0x3000) | 0x10);
    REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~0x3000) | 8);
    REG_DISP3DCNT &= (u16)~0x3020;
    REG_DISP3DCNT &= (u16)~0x3004;
    for (i = 0; i < 32; i++) {
        sToonTable[i] = (u16)((i << 0) | (i << 5) | (i << 10));
    }
    G3X_SetToonTable((s32)sToonTable);
    for (i = 0; i < 8; i++) {
        fog[i] = (u32)((i * 16) | ((i * 16 + 4) << 8) | ((i * 16 + 8) << 16) | ((i * 16 + 12) << 24));
    }
    G3X_SetFogTable(fog);
    G3X_SetFog(1, 0, 4, 0x7d00);
    REG_FOG_COLOR = 0x001f7dea;
    G3X_SetClearColor(0, 1, 0x7fff, 0x3f, 0);
    G3X_SetDisp1DotDepth(0);
    REG_VIEWPORT = 0xbfff0000;
    for (i = 0; i < 0x80; i++) {
        sShininessTable[i] = (u8)(255.0f * (float)pow((float)i / 127.0f, 1.75));
    }
    G3_Shininess(sShininessTable);
    REG_POWCNT |= 0x8000;
    REG_BLDCNT = 0;
    REG_SWAP = 2;
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    o->fovy = FX_Mul(0x14000, 0x47);
    o->nearClip = 0x1000;
    o->farClip = 0xfa0000;
    idx = (u16)(((s64)o->fovy * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    MTX_PerspectiveW(FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], 0x1555, o->nearClip, o->farClip, kProjectionScaleW, data_027e00a4);
    data_027e011c.f68 |= 1;
    NNS_GfdDefaultFuncAllocTexVram = (void *)Display_AllocTexVram;
    NNS_GfdDefaultFuncFreeTexVram = (void *)Display_FreeTexVram;
    gDisplayState.texVramUsed = 0;
    NNS_GfdInitFrmPlttVramManager(GX_GetSizeOfTexPltt(), 1);
    BgVram_Init(1, GX_GetSizeOfBG());
    BgVram_Init(2, GX_GetSizeOfSubBG());
    ObjVram_Init(1, GX_GetSizeOfOBJ());
    ObjVram_Init(2, GX_GetSizeOfSubOBJ());
    PaletteSlots_Init(1, 1);
    PaletteSlots_Init(2, 1);
    SpriteRenderer_Init();
    REG_DB_DISPCNT &= ~0x300010;
    REG_DB_DISPCNT &= ~0x60;
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & ~3) | 0);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 2);
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & ~3) | 1);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & ~3) | 3);
    REG_DB_BG0CNT &= (u16)~0x40;
    REG_DB_BG1CNT &= (u16)~0x40;
    REG_DB_BG2CNT &= (u16)~0x40;
    REG_DB_BG3CNT &= (u16)~0x40;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1000;
    o->vblankCount = 0;
    o->unk_14 = 0;
}

#pragma thumb reset

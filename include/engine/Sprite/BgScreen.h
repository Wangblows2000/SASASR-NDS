#ifndef ENGINE_SPRITE_BGSCREEN_H
#define ENGINE_SPRITE_BGSCREEN_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct B_0203d52c B_0203d52c;
typedef struct BgScreen BgScreen;
typedef struct CI_0203d52c CI_0203d52c;
typedef struct C_0203d52c C_0203d52c;
typedef struct CharInfo CharInfo;
typedef struct NameHash NameHash;
typedef struct PaletteInfo PaletteInfo;
typedef struct Res_0203d52c Res_0203d52c;
typedef struct ScreenInfo ScreenInfo;
typedef struct UnkStruct_0203d52c UnkStruct_0203d52c;

typedef u32 ScreenMask;

struct BgScreen {
    /* 000 */ PaletteInfo *paletteInfo;
    /* 004 */ CharInfo *charInfo;
    /* 008 */ ScreenInfo *screenInfo;  /* owned */
    /* 00c */ ScreenMask screens;  /* all callers pass 2 */
    /* 010 */ s32 unk_10;  /* 0, no reader found */
    /* 014 */ struct { u32 charBase; u32 screenBase; } vram[2];  /* main, sub */
    /* 024 */ u8 isLoaded[2];
    /* 026 */ u8 pad_26[0x2];
    /* 028 */ NameHash package;
    /* 02c */ NameHash charKey;
    /* 030 */ NameHash paletteKey;
};

struct Res_0203d52c {
    u8 pad0[0x10];
    void *f10;
};

struct B_0203d52c {
    u8 pad0[0x10];
    Res_0203d52c *res;  /* 0x10 */
    u8 pad14[0x38 - 0x14];
    void *f38;          /* 0x38 */
    void *f3c;          /* 0x3c */
    u8 pad40[4];
    u8 f44;             /* 0x44 */
    u8 f45;             /* 0x45 */
    u8 pad46[0x4c - 0x46];
    s32 count;          /* 0x4c */
};

struct CI_0203d52c {
    u8 pad0[8];
    void *f8;
};

struct C_0203d52c {
    CI_0203d52c *f0;
};

struct UnkStruct_0203d52c {
    PaletteInfo *a;      /* 0x00 */
    B_0203d52c *b;      /* 0x04 */
    C_0203d52c *c;      /* 0x08 */
    u32 flags;          /* 0x0c */
    u8 pad10[4];
    void *f14;          /* 0x14 */
    void *f18;          /* 0x18 */
    void *f1c;          /* 0x1c */
    void *f20;          /* 0x20 */
    u8 f24;             /* 0x24 */
    u8 f25;             /* 0x25 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern void *kSubBgSelect[];
extern void *kMainBgSelect[];

BgScreen *BgScreen_ctor(BgScreen *p, s32 a, s32 b, s32 c, s32 d);
s32 BgScreen_dtor(u8 *p0);
void BgScreen_LoadVram(UnkStruct_0203d52c *p, s32 idx);
void BgScreen_UnloadVram(BgScreen *p);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_BGSCREEN_H */

#ifndef ENGINE_GRAPHICS_SCREENFADE_H
#define ENGINE_GRAPHICS_SCREENFADE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct ScreenFade ScreenFade;
typedef struct UnkStruct_0203c278 UnkStruct_0203c278;

struct ScreenFade {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ u8 suppress;  /* no brightness is written while set; every new fade clears it */
    /* 011 */ u8 isFading;
    /* 012 */ u8 enabled;
    /* 013 */ u8 useAlphaBlend;  /* set by the loading picture: blend BG and OBJ, leave master brightness at 0 */
    /* 014 */ u16 colour;  /* 0 = to black, all else to white */
    /* 016 */ u8 pad_16[0x2];
    /* 018 */ fx32 speed;  /* per step */
    /* 01c */ fx32 level;  /* 0 .. 1f.000 */
    /* 020 */ fx32 target;
};

struct UnkStruct_0203c278 {
    void *vt;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u16 f14;
    u8 pad16[6];
    s32 f1c;
    s32 f20;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 ScreenFade_vtable[];

UnkStruct_0203c278 *ScreenFade_ctor(UnkStruct_0203c278 *p);
void ScreenFade_FadeTo(u8 *p0, s32 p1, s32 p2, s32 p3);
void ScreenFade_SetLevel(u8 *p0, s32 p1, s32 p2);
void ScreenFade_FlashWhite(s32 p0, s32 p1);
void ScreenFade_Draw(ScreenFade *p, int n);
void ScreenFade_ApplyBlend(ScreenFade *p);
s32 ScreenFade_dtor(u8 *p0);
s32 ScreenFade_deletingDtor(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_SCREENFADE_H */

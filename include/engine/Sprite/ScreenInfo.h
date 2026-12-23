#ifndef ENGINE_SPRITE_SCREENINFO_H
#define ENGINE_SPRITE_SCREENINFO_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dScreenData NNSG2dScreenData;
typedef struct ScreenInfo ScreenInfo;

struct NNSG2dScreenData {
    /* 000 */ u16 screenWidth;
    /* 002 */ u16 screenHeight;
    /* 004 */ u16 colorMode;
    /* 006 */ u16 screenFormat;
    /* 008 */ u32 szByte;
    /* 00c */ u32 rawData[1];
};

struct ScreenInfo {
    /* 000 */ NNSG2dScreenData *screenData;
};

#ifdef __cplusplus
extern "C" {
#endif

s32 ScreenInfo_ctor(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_SCREENINFO_H */

#ifndef ENGINE_INPUT_PAD_H
#define ENGINE_INPUT_PAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct Pad Pad;
typedef struct SaveCard SaveCard;
typedef struct UnkStruct_02036e08 UnkStruct_02036e08;

struct Pad {
    /* 000 */ s32 a;
    /* 004 */ s32 b;
    /* 008 */ s32 r;
    /* 00c */ s32 l;
    /* 010 */ s32 start;
    /* 014 */ s32 select;
    /* 018 */ s32 x;
    /* 01c */ s32 y;
    /* 020 */ s32 debugButton;
    /* 024 */ s32 left;
    /* 028 */ s32 right;
    /* 02c */ s32 up;
    /* 030 */ s32 down;
    /* 034 */ u8 unk_34[4];
    /* 038 */ u8 touchEnabled;
    /* 039 */ u8 skipTouchInit;
    /* 03a */ u8 touchAvailable;
    /* 03b */ u8 pad_3b[0x1];
    /* 03c */ s32 touchX;  /* +3c -1 = not touched */
    /* 040 */ s32 touchY;
    /* 044 */ u8 isSampling;
    /* 045 */ u8 pad_45[0x3];
    /* 048 */ s32 frames;
    /* 04c */ u8 touchJustPressed;
    /* 04d */ u8 lidClosedOnline;  /* lid closed while a link is open */
    /* 04e */ u8 soundWasMuted;
    /* 04f */ u8 rumbleWasPaused;
    /* 050 */ u8 sleepDisabled;
};

struct UnkStruct_02036e08 {
    u32 data[14];
    u8 f38;
    u8 f39;
    u8 f3a;
    u8 pad3b;
    s32 f3c;
    s32 f40;
    u8 f44;
    u8 pad45[3];
    s32 f48;
    u8 pad4c;
    u8 f4d;
    u8 pad4e[2];
    u8 f50;
};

#ifdef __cplusplus
extern "C" {
#endif

extern SaveCard *gSaveCard;
extern u8 sRumblePaused[];

UnkStruct_02036e08 *Pad_ctor(UnkStruct_02036e08 *o, BOOL open);
void Pad_UpdateLid(Pad *p);
u16 Pad_Update(Pad *p);
BOOL Pad_EnableTouch(Pad *o);
void Pad_DisableTouch(u8 *p0);
void Pad_UpdateTouch(Pad *p);
BOOL Pad_IsBJustPressed(Pad *o);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_INPUT_PAD_H */

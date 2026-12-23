#ifndef ENGINE_SPRITE_CHARINFO_H
#define ENGINE_SPRITE_CHARINFO_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/BgScreen.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"

typedef struct AnimatedSprite AnimatedSprite;
typedef struct CharInfo CharInfo;
typedef struct NNSG2dCharacterData NNSG2dCharacterData;
typedef struct NNSG2dImageProxy NNSG2dImageProxy;
typedef struct NameHash NameHash;
typedef struct UiObject UiObject;
typedef struct UnkStruct_0203e820 UnkStruct_0203e820;
typedef struct UnkStruct_0203e940 UnkStruct_0203e940;
typedef struct UnkTree_0203e414 UnkTree_0203e414;
typedef struct UnkTree_0211546c UnkTree_0211546c;
typedef struct W10AvlNode W10AvlNode;
typedef struct W10AvlTree W10AvlTree;

struct CharInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ NNSG2dCharacterData *charData;  /* {u16 H, u16 W, pixelFmt, mapping, characterFmt, size, data} */
    /* 014 */ NNSG2dImageProxy imageProxy;  /* size 24; [1] main and [2] sub address at this +18 and +1c */
    /* 038 */ u32 vram[2];  /* main, sub: OBJ byte offset for a sprite, character base for a background */
    /* 040 */ ScreenMask screens;  /* fixed when the object is first loaded */
    /* 044 */ u8 isLoaded[2];  /* main, sub */
    /* 046 */ u8 pad_46[0x2];
    /* 048 */ NameHash key;
    /* 04c */ s32 useCount;  /* users of the video memory */
};

struct UnkTree_0211546c {
    UiObject *root;
};

struct UnkTree_0203e414 {
    AnimatedSprite *root;
};

struct UnkStruct_0203e940 {
    u8 pad0[0x18];
    s32 f18[2];
    u8 pad20[0x18];
    s32 f38[2];
    u32 f40;
    u8 f44[2];
    u8 pad46[6];
    s32 f4c;
};

struct UnkStruct_0203e820 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    NNSG2dCharacterData *f10;
    u8 f14[0x24];
    s32 f38;
    s32 f3c;
    s32 f40;
    u8 f44;
    u8 f45;
    u8 pad46[2];
    NameHash f48;
    s32 f4c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkTree_0211546c sCharInfoTree;

void CharInfoCache_Add(u8 *p0);
void CharInfoCache_Delete(NameHash k);
AnimatedSprite *CharInfoCache_Find(NameHash k);
BOOL CharInfoTree_Insert(UnkTree_0203e414 *t, AnimatedSprite *n);
BOOL CharInfoTree_Remove(W10AvlTree *t, W10AvlNode *n);
void CharInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n);
W10AvlNode *CharInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp);
W10AvlNode *CharInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp);
UnkStruct_0203e820 *CharInfo_ctor(UnkStruct_0203e820 *p, void *b, s32 c, NameHash k);
void CharInfo_LoadVram(CharInfo *p);
void CharInfo_UnloadVram(UnkStruct_0203e940 *p);
void __sinit_CharInfo_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_CHARINFO_H */

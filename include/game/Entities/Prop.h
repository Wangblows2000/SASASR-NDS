#ifndef GAME_ENTITIES_PROP_H
#define GAME_ENTITIES_PROP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Model/TexAnim.h"
#include "game/Entities/Entity.h"

typedef struct Entity Entity;
typedef struct ModelAnim ModelAnim;
typedef struct Prop Prop;
typedef struct PropParams PropParams;
typedef struct TexAnim TexAnim;
typedef struct TexAnimState TexAnimState;
typedef struct UnkObj_0201f5a4 UnkObj_0201f5a4;
typedef struct UnkStruct_0201f5a4 UnkStruct_0201f5a4;
typedef struct UnkStruct_0201f654 UnkStruct_0201f654;

struct Prop {
    /* 000 */ Entity base;
    /* 050 */ u32 packageHash;  /* Entity: +40 Model *model, +49 u8 active key of the package the model comes from */
    /* 054 */ u8 hideWhenDone;  /* hide the prop when the animation has ended */
    /* 055 */ u8 pad_55[0x3];
    /* 058 */ s32 startFrame;
    /* 05c */ ModelAnim *anim;  /* shared "_anim" data, may be NULL */
    /* 060 */ TexAnim *texAnim;  /* shared "_texanim" data, may be NULL */
    /* 064 */ TexAnimState texAnimState;  /* Model+78 points here */
};

struct PropParams {
    /* 000 */ u32 packageHash;
    /* 004 */ const char *name;  /* base name, "_anim" and "_texanim" are appended */
    /* 008 */ void *modelData;  /* NULL = load it by name */
    /* 00c */ u32 unk_c;
    /* 010 */ s32 renderLayer;
    /* 014 */ u8 hideWhenDone;
    /* 015 */ u8 pad_15[0x3];
    /* 018 */ s32 startFrame;
};

struct UnkObj_0201f5a4 {
    void (**vt)(struct UnkObj_0201f5a4 *);
};

struct UnkStruct_0201f5a4 {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0201f5a4 *f40;
    u8 pad44[0x18];
    void *f5c;
    void *f60;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02104f40[];
extern u8 Prop_vtable[];
extern char data_02104f8c[];
extern char data_02104f94[];
extern u8 sPropTypeHashGuard[];
extern u8 sPropTypeHash[];

BOOL Prop_Init(Prop *o, const PropParams *a);
UnkStruct_0201f5a4 *Prop_dtor(UnkStruct_0201f5a4 *p);
UnkStruct_0201f5a4 *Prop_deletingDtor(UnkStruct_0201f5a4 *p);
void Prop_Update(UnkStruct_0201f654 *p);
void Prop_SetVisible(u8 *p0, s32 p1);
void Prop_GetTypeHash(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_PROP_H */

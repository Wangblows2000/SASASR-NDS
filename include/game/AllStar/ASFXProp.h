#ifndef GAME_ALLSTAR_ASFXPROP_H
#define GAME_ALLSTAR_ASFXPROP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "engine/Model/TexAnim.h"

typedef struct ASFXProp ASFXProp;
typedef struct ASFXPropParams ASFXPropParams;
typedef struct ModelAnim ModelAnim;
typedef struct ModelData ModelData;
typedef struct Model_0203b414 Model_0203b414;
typedef struct NameHash NameHash;
typedef struct Names_0203b414 Names_0203b414;
typedef struct Obj_0203b414 Obj_0203b414;
typedef struct Sub_0203b414 Sub_0203b414;
typedef struct TexAnim TexAnim;
typedef struct TexAnimState TexAnimState;
typedef struct TexturePack TexturePack;
typedef struct UnkObj_0203b608 UnkObj_0203b608;
typedef struct UnkObj_0203b674 UnkObj_0203b674;
typedef struct UnkStruct_0203b608 UnkStruct_0203b608;
typedef struct UnkStruct_0203b674 UnkStruct_0203b674;
typedef struct UnkStruct_0203b6e8 UnkStruct_0203b6e8;
typedef struct UnkStruct_0203b75c UnkStruct_0203b75c;
typedef struct UnkTab_0203b75c UnkTab_0203b75c;
typedef struct Vec_0203b414 Vec_0203b414;

struct ASFXProp {
    /* 000 */ u8 pad_0[0x50];
    /* 050 */ NameHash package;
    /* 054 */ struct ModelAnim *anims[7];  /* AsfxAnim */
    /* 070 */ struct TexAnim *texAnims[7];
    /* 08c */ TexAnimState texAnimState;
    /* 094 */ s32 state;  /* AsfxState */
    /* 098 */ s32 character;
};

struct ASFXPropParams {
    /* 000 */ s32 character;
    /* 004 */ NameHash package;
    /* 008 */ const char *name;
    /* 00c */ ModelData *modelData;
    /* 010 */ TexturePack *textures;
    /* 014 */ s32 layer;
};

struct Vec_0203b414 { s32 x, y, z; };

struct Names_0203b414 { const char *n[7]; };

struct Sub_0203b414 {
    u8 pad0[0xd];
    u8 fd;
};

struct Model_0203b414 {
    u8 pad0[0x10];
    void *f10;
    Sub_0203b414 **f14;
    u8 pad18[0x2d - 0x18];
    u8 f2d;
};

struct Obj_0203b414 {
    u8 pad0[0x34];
    Vec_0203b414 scale;
    Model_0203b414 *f40;
    u8 pad44[0x50 - 0x44];
    NameHash f50;
    void *f54[1];
    void *f58;
    void *f5c;
    u8 pad60[0x70 - 0x60];
    void *f70[7];
    u8 pad8c[0x98 - 0x8c];
    u32 f98;
};

struct UnkTab_0203b75c {
    s32 v;
    s32 pad;
};

struct UnkObj_0203b674 {
    void (**vt)(struct UnkObj_0203b674 *);
};

struct UnkStruct_0203b674 {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0203b674 *f40;
    u8 pad44[0x10];
    void *f54[7];
    void *f70[7];
};

struct UnkObj_0203b608 {
    void (**vt)(struct UnkObj_0203b608 *);
};

struct UnkStruct_0203b608 {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0203b608 *f40;
    u8 pad44[0x10];
    void *f54[7];
    void *f70[7];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02107d30[];
extern Names_0203b414 kAsfxAnimNames;
extern u8 ASFXProp_vtable[];
extern UnkTab_0203b75c kAsfxOnTiming[];
extern UnkTab_0203b75c kAsfxOffTiming[];
extern char data_02107e3c[];
extern char data_02107e4c[];
extern char data_02107e5c[];
extern u8 sASFXPropTypeHash[];
extern u8 sASFXPropTypeHashGuard[];
extern s32 sAsfxScales[];

BOOL ASFXProp_Init(Obj_0203b414 *o, const ASFXPropParams *d);
UnkStruct_0203b608 *ASFXProp_dtor(UnkStruct_0203b608 *p);
UnkStruct_0203b674 *ASFXProp_deletingDtor(UnkStruct_0203b674 *p);
void ASFXProp_Update(UnkStruct_0203b6e8 *p);
void ASFXProp_SetVisible(u8 *p0, s32 p1);
void ASFXProp_SetState(UnkStruct_0203b75c *p, int state);
void ASFXProp_GetTypeHash(u8 *p0);
void __sinit_ASFXProp_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ALLSTAR_ASFXPROP_H */

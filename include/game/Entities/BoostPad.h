#ifndef GAME_ENTITIES_BOOSTPAD_H
#define GAME_ENTITIES_BOOSTPAD_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct BoostPad BoostPad;
typedef struct Entity Entity;
typedef struct NameHash NameHash;
typedef struct UnkStruct_0200e2c0 UnkStruct_0200e2c0;
typedef struct UnkStruct_0200e2c0_Sub UnkStruct_0200e2c0_Sub;

struct BoostPad {
    /* 000 */ Entity base;
    /* 050 */ s32 cooldown;  /* 10 frames after a boost */
    /* 054 */ s32 pathNode;
    /* 058 */ u8 ownsTexAnim;  /* this pad created sBoostPadTexAnim and advances sBoostPadTexAnimState */
};

struct UnkStruct_0200e2c0_Sub {
    u8 unk0[0x44];
    u32 unk44;
    u8 unk48[0x30];
    void *unk78;
};

struct UnkStruct_0200e2c0 {
    u8 unk0[0x40];
    UnkStruct_0200e2c0_Sub *unk40;
    u8 unk44[0xc];
    u32 unk50;
    u8 unk54[4];
    u8 unk58;
};

#ifdef __cplusplus
extern "C" {
#endif

extern fx32 kBoostPadHeight;
extern char data_02103d3c[];
extern u8 BoostPad_vtable[];
extern char data_02103d8c[];
extern char data_02103d94[];
extern char data_02103da0[];
extern NameHash sBoostPadTypeHash;
extern u32 sBoostPadTypeHashGuard;
extern u8 sBoostPadTexAnim[];
extern u8 sBoostPadTexAnimState[];

BOOL BoostPad_Init(UnkStruct_0200e2c0 *s);
s32 BoostPad_dtor(u8 *p0);
s32 BoostPad_deletingDtor(u8 *p0);
BOOL BoostPad_PostInit(BoostPad *p);
void BoostPad_PlaceOnTrack(BoostPad *self);
void BoostPad_Update(BoostPad *s);
void Entity_SetStringProperty(void);
void Entity_SetBoolProperty(void);
void Entity_SetEnumProperty(void);
void Entity_SetColourProperty(void);
void Entity_SetVectorProperty(void);
void Entity_SetFixedProperty(void);
void Entity_SetIntProperty(void);
void Entity_Draw(void);
void BoostPad_GetTypeHash(NameHash *out);
void __sinit_BoostPad_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_BOOSTPAD_H */

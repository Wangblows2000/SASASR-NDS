#ifndef GAME_ENTITIES_GATE_H
#define GAME_ENTITIES_GATE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Entity Entity;
typedef struct Gate Gate;
typedef struct NameHash NameHash;
typedef struct UnkHash_02017154 UnkHash_02017154;
typedef struct UnkHash_0201716c UnkHash_0201716c;
typedef struct UnkObj_0201723c_Gate_PostInit UnkObj_0201723c_Gate_PostInit;

struct Gate {
    /* 000 */ Entity base;
    /* 050 */ s32 pathNode;
    /* 054 */ s32 unk_54;
    /* 058 */ u8 clampToGround;
    /* 059 */ u8 pad_59[0x3];
    /* 05c */ s32 size;  /* GateSize */
    /* 060 */ s32 colour;  /* GateColour */
    /* 064 */ s32 timeBonus;  /* seconds: 2, 5, 10, 15, -5, -10 */
};

struct UnkHash_02017154 { u32 v; };

struct UnkHash_0201716c {
    u32 v;
};

#ifdef __cplusplus
extern "C" {
#endif

extern fx32 sGateTuning;
extern s32 kGateTimeBonusMinus10[];
extern s32 kGateTimeBonusMinus5[];
extern s32 kGateTimeBonusPlus15[];
extern s32 kGateTimeBonusPlus10[];
extern s32 kGateTimeBonusPlus5[];
extern s32 kGateTimeBonusPlus2[];
extern s32 kGatePropTimeBonus[];
extern s32 kGateColourRed[];
extern s32 kGateColourYellow[];
extern s32 kGateColourGreen[];
extern s32 kGateSizeLarge[];
extern s32 kGateSizeNormal[];
extern s32 kGateSizeSmall[];
extern s32 kGatePropSize[];
extern s32 kGatePropColour[];
extern s32 kGatePropClampToGround[];
extern char data_02104218[];
extern u8 Gate_vtable[];
extern char data_02104264[];
extern char data_0210426c[];
extern char data_02104278[];
extern char data_02104284[];
extern char data_0210428c[];
extern char data_0210429c[];
extern char data_021042ac[];
extern char data_021042b4[];
extern char data_021042bc[];
extern char data_021042c4[];
extern const char data_021042cc[];
extern const char data_021042dc[];
extern const char data_021042e4[];
extern const char data_021042ec[];
extern const char data_021042f4[];
extern const char data_021042fc[];
extern const char data_02104304[];
extern const char data_0210430c[];
extern const char data_02104314[];
extern const char data_02104318[];
extern const char data_02104324[];
extern const char data_02104328[];
extern const char data_0210432c[];
extern const char data_02104330[];
extern const char data_02104334[];
extern const char data_02104338[];
extern u32 sGateTypeHashGuard;
extern NameHash sGateTypeHash;

s32 Gate_Init(u8 *p0);
s32 Gate_dtor(u8 *p0);
s32 Gate_deletingDtor(u8 *p0);
void Gate_SetBoolProperty(Gate *o, UnkHash_02017154 h, u8 v);
void Gate_SetEnumProperty(Gate *o, UnkHash_0201716c cat, UnkHash_0201716c val);
BOOL Gate_PostInit(UnkObj_0201723c_Gate_PostInit *o);
void GameMode_AddGate(void);
void Gate_PlaceOnTrack(Gate *o);
void Gate_Update(void);
void Gate_GetTypeHash(NameHash *out);
void __sinit_Gate_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_GATE_H */

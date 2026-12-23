#ifndef ENGINE_MODEL_ANIMPLAYER_H
#define ENGINE_MODEL_ANIMPLAYER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Model/ModelAnim.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AnimPlayer AnimPlayer;
typedef struct AnimSlot AnimSlot;
typedef struct Chan_02004b18 Chan_02004b18;
typedef struct Model Model;
typedef struct ModelAnim ModelAnim;
typedef struct ModelAnimState ModelAnimState;
typedef struct Obj_02004b18 Obj_02004b18;
typedef struct UnkStruct_02004f4c UnkStruct_02004f4c;
typedef struct UnkStruct_02004f4c_Sub UnkStruct_02004f4c_Sub;

struct AnimSlot {
    /* 000 */ s32 loops;  /* times the end was reached */
    /* 004 */ ModelAnim *anim;
    /* 008 */ s32 userData;  /* stored and copied, no reader in this segment */
    /* 00c */ s32 mode;  /* AnimMode */
    /* 010 */ fx32 frame;
    /* 014 */ fx32 step;  /* speed * 0.5, frames per update */
    /* 018 */ fx32 speed;
    /* 01c */ u8 attached;  /* its state is in the list of the model */
};

struct AnimPlayer {
    /* 000 */ struct Model *model;
    /* 004 */ AnimSlot current;  /* 24 */
    /* 024 */ ModelAnimState currentState;
    /* 034 */ AnimSlot next;  /* 54 */
    /* 054 */ ModelAnimState nextState;  /* being blended in */
    /* 064 */ u8 isBlending;
    /* 065 */ u8 pad_65[0x3];
    /* 068 */ AnimSlot queued;  /* 88 */
    /* 088 */ ModelAnimState queuedState;
    /* 098 */ u8 hasQueued;  /* read by Update; only ever cleared in this segment */
    /* 099 */ u8 pad_99[0x3];
    /* 09c */ ModelAnim *defaultAnim;
    /* 0a0 */ s32 defaultUserData;
    /* 0a4 */ fx32 defaultSpeed;
    /* 0a8 */ s32 blendFrame;
    /* 0ac */ s32 blendLength;
    /* 0b0 */ u8 snapBlend;  /* next weight is rounded to 0 or 1 */
};

struct Chan_02004b18 {
    s32 f0;
    s32 id;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 active;
    ModelAnimState sub;
};

struct Obj_02004b18 {
    void *h;
    Chan_02004b18 a;
    Chan_02004b18 b;
    u8 f64;
    u8 pad65[0x98 - 0x65];
    u8 f98;
    u8 pad99[0xa8 - 0x99];
    s32 fa8;
    s32 fac;
};

struct UnkStruct_02004f4c_Sub {
    u32 unk0;
    ModelAnim *unk4;
    u8 unk8[8];
    s32 unk10;
    u8 unk14[0x1c];
};

struct UnkStruct_02004f4c {
    u32 unk0;
    UnkStruct_02004f4c_Sub unk4;
    UnkStruct_02004f4c_Sub unk34;
    u8 unk64;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sByteAngleTableReady;
extern fx32 sByteAngleTable[];

AnimPlayer *AnimPlayer_ctor(AnimPlayer *self, u32 a);
void AnimPlayer_dtor(void);
void AnimPlayer_Play(Obj_02004b18 *o, s32 id, s32 p2, s32 p3, s32 p4, s32 p5);
void AnimPlayer_SetFrame(u8 *p0, s32 p1);
void AnimPlayer_PlayDefault(s32 p0, s32 p1);
void AnimPlayer_SetDefault(AnimPlayer *self, u32 a, u32 b, u32 c);
void AnimPlayer_Update(AnimPlayer *o);
BOOL AnimPlayer_PlayAtFrame(UnkStruct_02004f4c *self, ModelAnim *res, u32 a, u32 b, u32 c, s32 pos, u32 d);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MODEL_ANIMPLAYER_H */

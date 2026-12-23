#ifndef ENGINE_MODEL_TEXANIM_H
#define ENGINE_MODEL_TEXANIM_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/EntityManager.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct NameHash NameHash;
typedef struct TexAnim TexAnim;
typedef struct TexAnimFile TexAnimFile;
typedef struct TexAnimState TexAnimState;
typedef struct UnkStruct_Handle4 UnkStruct_Handle4;

struct TexAnimState {
    /* 000 */ s32 frame;
    /* 004 */ TexAnim *anim;  /* shared "_texanim" data (TexAnim_Load) */
};

struct TexAnim {
    /* 000 */ void *unk_0;
    /* 004 */ NameHash key;
    /* 008 */ s32 refCount;
    /* 00c */ TexAnimFile *data;
    /* 010 */ NameHash package;
    /* 014 */ NameHash name;
    /* 018 */ fx32 *rotKeys;
    /* 01c */ s32 numRotKeys;
    /* 020 */ fx32 *transKeys;
    /* 024 */ s32 numTransKeys;
    /* 028 */ fx32 *scaleKeys;
    /* 02c */ s32 numScaleKeys;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 TexAnim_vtable[];

void *TexAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c);
TexAnim *TexAnim_dtor(TexAnim *self);
TexAnim *TexAnim_deletingDtor(TexAnim *self);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MODEL_TEXANIM_H */

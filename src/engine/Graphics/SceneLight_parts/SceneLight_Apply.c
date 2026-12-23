#include <nitro/types.h>
#include "base.h"

typedef struct SceneLight SceneLight;
typedef struct UnkStruct_027e009c_SceneLight_Apply UnkStruct_027e009c_SceneLight_Apply;
typedef struct UnkStruct_027e011c_SceneLight_Apply UnkStruct_027e011c_SceneLight_Apply;
typedef struct VecFx32 VecFx32;

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct SceneLight {
    /* 000 */ VecFx32 direction;  /* start (-7fff, 0, 0) */
    /* 00c */ u16 colour;  /* start 7c1f */
    /* 00e */ u16 ambient;  /* race default 3e34 */
};

struct UnkStruct_027e011c_SceneLight_Apply {
    u32 unk0;
    u32 lightVec;
    u8 unk8[0x60];
    u32 flags;
};

struct UnkStruct_027e009c_SceneLight_Apply {
    u8 unk0[0x4c];
    u32 lightColor;
};

#pragma thumb on

extern UnkStruct_027e011c_SceneLight_Apply data_027e011c;
extern UnkStruct_027e009c_SceneLight_Apply gG3dState;

void SceneLight_Apply(SceneLight *p) {
    data_027e011c.lightVec = (((s16)p->direction.x >> 3) & 0x3ff) | ((((s16)p->direction.y >> 3) & 0x3ff) << 10) | ((((s16)p->direction.z >> 3) & 0x3ff) << 20);
    gG3dState.lightColor = p->colour;
    data_027e011c.flags |= 2;
}

#pragma thumb reset

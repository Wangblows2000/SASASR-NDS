#ifndef ENGINE_GRAPHICS_SCENELIGHT_H
#define ENGINE_GRAPHICS_SCENELIGHT_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"

typedef struct SceneLight SceneLight;
typedef struct UnkStruct_027e009c_SceneLight_Apply UnkStruct_027e009c_SceneLight_Apply;
typedef struct VecFx32 VecFx32;

struct SceneLight {
    /* 000 */ VecFx32 direction;  /* start (-7fff, 0, 0) */
    /* 00c */ u16 colour;  /* start 7c1f */
    /* 00e */ u16 ambient;  /* race default 3e34 */
};

struct UnkStruct_027e009c_SceneLight_Apply {
    u8 unk0[0x4c];
    u32 lightColor;
};

#ifdef __cplusplus
extern "C" {
#endif

void SceneLight_ctor(u8 *p0);
void SceneLight_dtor(void);
void SceneLight_Apply(SceneLight *p);
void SceneLight_Set(SceneLight *self, const VecFx32 *dir, u16 color);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_SCENELIGHT_H */

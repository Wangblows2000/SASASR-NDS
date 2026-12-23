#include <nitro/types.h>
#include "engine/Graphics/SceneLight.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_vec.h"

#pragma thumb on

void SceneLight_Set(SceneLight *self, const VecFx32 *dir, u16 color) {
    s32 i;
    self->colour = color;
    self->direction.x = dir->x;
    self->direction.y = dir->y;
    self->direction.z = dir->z;
    VEC_Normalize(&self->direction, &self->direction);
    for (i = 0; i < 3; i++) {
        if (((s32 *)&self->direction)[i] == 0x1000) ((s32 *)&self->direction)[i]--;
    }
}

#pragma thumb reset

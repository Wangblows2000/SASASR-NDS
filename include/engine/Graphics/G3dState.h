#ifndef ENGINE_GRAPHICS_G3DSTATE_H
#define ENGINE_GRAPHICS_G3DSTATE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/SceneLight.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct G3dState G3dState;
typedef union MtxFx33 MtxFx33;
typedef union MtxFx43 MtxFx43;
typedef struct UnkStruct_027e009c_SceneLight_Apply UnkStruct_027e009c_SceneLight_Apply;
typedef struct VecFx32 VecFx32;

struct G3dState {
    /* 000 */ u32 cmd0;  /* 33101610: MTX_MODE, MTX_LOAD_4x4, MTX_MODE, LIGHT_COLOR */
    /* 004 */ u32 mtxModeProj;  /* 0 */
    /* 008 */ fx32 projMtx[16];  /* data_027e00a4 */
    /* 048 */ u32 mtxModePosVec;  /* 2 */
    /* 04c */ u32 lightColour;
    /* 050 */ u32 cmd1;  /* 1b193217: MTX_LOAD_4x3, LIGHT_VECTOR, MTX_MULT_4x3, MTX_SCALE; data_027e00ec */
    /* 054 */ fx32 viewMtx[12];  /* data_027e00f0 */
    /* 084 */ u32 lightVector;  /* 3 x 10 bits */
    /* 088 */ MtxFx33 rotation;  /* data_027e0124 */
    /* 0ac */ VecFx32 translation;
    /* 0b8 */ VecFx32 scale;
    /* 0c4 */ VecFx32 eye;
    /* 0d0 */ VecFx32 up;
    /* 0dc */ VecFx32 at;
    /* 0e8 */ u32 dirty;  /* G3dDirty; not 0 = send from cmd0 on (30 words), else from cmd1 (1c words) */
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_027e009c_SceneLight_Apply gG3dState;
extern u8 data_027e00ec[];
extern MtxFx43 data_027e00f0;

void G3dState_Init(void);
void G3dState_Flush(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_G3DSTATE_H */

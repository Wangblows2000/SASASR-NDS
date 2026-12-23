#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef union MtxFx33 MtxFx33;
typedef struct VecFx32 VecFx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

union MtxFx33 {
    /* 000 */ struct { fx32 _00, _01, _02, _10, _11, _12, _20, _21, _22; };
    /* 000 */ fx32 m[3][3];
    /* 000 */ fx32 a[9];
};

#endif /* GAME_TYPES_H */

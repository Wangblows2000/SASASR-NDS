#ifndef ENGINE_TYPES_H
#define ENGINE_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Quat Quat;
typedef struct QuatConstants QuatConstants;

struct Quat {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
    /* 00c */ fx32 w;
};

struct QuatConstants {
    /* 000 */ fx32 limits[4];  /* 4, 4, 0, 4: small limits */
    /* 010 */ Quat identity;
    /* 020 */ Quat zero;
};

#endif /* ENGINE_TYPES_H */

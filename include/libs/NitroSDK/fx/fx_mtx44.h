#ifndef LIBS_NITROSDK_FX_FX_MTX44_H
#define LIBS_NITROSDK_FX_FX_MTX44_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Mtx44 Mtx44;
typedef struct Mtx44_020cd588 Mtx44_020cd588;
typedef struct Mtx44_020cd6d4 Mtx44_020cd6d4;

struct Mtx44 { fx32 m[16]; };

struct Mtx44_020cd6d4 {
    fx32 m[16];
};

struct Mtx44_020cd588 {
    fx32 m[16];
};

#ifdef __cplusplus
extern "C" {
#endif

void MTX_Identity44_(void *m);
void MTX_Concat44(const Mtx44 *a, const Mtx44 *b, Mtx44 *ab);
void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, Mtx44_020cd588 *mtx);
void MTX_OrthoW(fx32 a, fx32 b, fx32 c, fx32 d, fx32 e, fx32 f, fx32 w, Mtx44_020cd6d4 *mtx);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_MTX44_H */

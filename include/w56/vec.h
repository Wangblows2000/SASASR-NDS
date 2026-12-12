#ifndef W56_VEC_H
#define W56_VEC_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { fx32 x, y, z; } W56Vec;
fx32 func_020cdcfc(const W56Vec *a, const W56Vec *b);
fx32 func_020cd8e8(fx32 a, fx32 b);
#ifdef __cplusplus
}
#endif
#endif

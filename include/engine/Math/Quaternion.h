#ifndef ENGINE_MATH_QUATERNION_H
#define ENGINE_MATH_QUATERNION_H

#include <nitro/types.h>
#include "base.h"
#include "engine/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Mtx33_020378cc Mtx33_020378cc;
typedef struct Quat Quat;
typedef struct QuatConstants QuatConstants;

struct Mtx33_020378cc {
    fx32 _00, _01, _02;
    fx32 _10, _11, _12;
    fx32 _20, _21, _22;
};

#ifdef __cplusplus
extern "C" {
#endif

extern QuatConstants sQuatConstants;

void Quat_Normalize(s32 *q);
void Quat_Slerp(Quat *a, const Quat *b, const fx32 *t);
void Quat_ToMtx33(const Quat *q, fx32 *m);
void Quat_FromMtx33(Quat *q, const Mtx33_020378cc *m);
void Quat_Pack(u16 *out, Quat *q);
void Quat_Unpack(s32 *out, const u16 *in);
void __sinit_Quaternion_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MATH_QUATERNION_H */

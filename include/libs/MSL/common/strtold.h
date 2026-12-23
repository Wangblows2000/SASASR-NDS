#ifndef LIBS_MSL_COMMON_STRTOLD_H
#define LIBS_MSL_COMMON_STRTOLD_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkInf_020e3a6c UnkInf_020e3a6c;
typedef struct UnkNan_020e3a6c UnkNan_020e3a6c;

typedef int (*UnkReadFn_020e3a6c)(void *ctx, int ch, int op);

struct UnkInf_020e3a6c { u8 s[9]; };

struct UnkNan_020e3a6c { u8 s[5]; };

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkNan_020e3a6c data_02102f84;
extern const UnkInf_020e3a6c data_02102f8c;
extern double __double_huge;

double __strtold(int maxWidth, UnkReadFn_020e3a6c rd, void *ctx, int *nread, int *ovf);
double strtod(const char *s, char **end);
void atof(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_STRTOLD_H */

#ifndef LIBS_MSL_COMMON_STRTOUL_H
#define LIBS_MSL_COMMON_STRTOUL_H

#include <nitro/types.h>
#include "base.h"

typedef int (*UnkReadFn_020e4450)(void *ctx, int ch, int op);

typedef int (*UnkReadFn_020e4748)(void *ctx, int ch, int op);

#ifdef __cplusplus
extern "C" {
#endif

u32 __strtoul(int base, int maxWidth, UnkReadFn_020e4450 rd, void *ctx, int *nread, int *neg, int *ovf);
unsigned long strtoul(const char *s, char **end, int base);
long strtol(const char *s, char **end, int base);
u64 __strtoull(int base, int maxWidth, UnkReadFn_020e4748 rd, void *ctx, int *nread, int *neg, int *ovf);
void atoi(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_STRTOUL_H */

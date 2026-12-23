#ifndef LIBS_MSL_COMMON_RAND_H
#define LIBS_MSL_COMMON_RAND_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sNext_rand[];

s32 rand(void);
void srand(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_RAND_H */

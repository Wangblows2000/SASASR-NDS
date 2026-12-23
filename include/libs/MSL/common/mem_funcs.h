#ifndef LIBS_MSL_COMMON_MEM_FUNCS_H
#define LIBS_MSL_COMMON_MEM_FUNCS_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void __fill_mem(void *dst, int val, u32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_MEM_FUNCS_H */

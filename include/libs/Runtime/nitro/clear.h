#ifndef LIBS_RUNTIME_NITRO_CLEAR_H
#define LIBS_RUNTIME_NITRO_CLEAR_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void *__clear(void *dst, u32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_NITRO_CLEAR_H */

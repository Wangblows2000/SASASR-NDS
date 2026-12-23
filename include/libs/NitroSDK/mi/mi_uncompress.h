#ifndef LIBS_NITROSDK_MI_MI_UNCOMPRESS_H
#define LIBS_NITROSDK_MI_MI_UNCOMPRESS_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void MI_UncompressLZ8(const void *src, void *dest);
void MI_UncompressLZ16(const void *src, void *dest);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_UNCOMPRESS_H */

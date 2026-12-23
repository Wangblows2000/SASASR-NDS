#ifndef LIBS_NITROSDK_MI_MI_UNCOMP_STREAM_H
#define LIBS_NITROSDK_MI_MI_UNCOMP_STREAM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void MI_InitUncompContextLZ(u8 *p0, s32 p1, u8 *p2);
s32 MI_ReadUncompLZ8(void *ctx, const u8 *src, u32 len);
s32 MI_ReadUncompLZ16(void *ctx, const u8 *src, u32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_UNCOMP_STREAM_H */

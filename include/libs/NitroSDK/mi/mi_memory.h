#ifndef LIBS_NITROSDK_MI_MI_MEMORY_H
#define LIBS_NITROSDK_MI_MI_MEMORY_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void MIi_CpuClear16(u16 v, void *dst, s32 size);
void MIi_CpuCopy16(const void *src, void *dst, s32 size);
void MIi_CpuClear32(u32 v, void *dst, s32 size);
void MIi_CpuCopy32(const void *src, void *dst, s32 size);
void MIi_CpuSend32(const void *src, volatile void *dst, s32 size);
void MIi_CpuClearFast(u32 data, void *dest, u32 size);
void MIi_CpuCopyFast(const void *src, void *dest, u32 size);
void MI_Copy32B(const void *src, void *dst);
void MI_Copy36B(const void *src, void *dst);
void MI_CpuFill8(void *dest, u8 data, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_MEMORY_H */

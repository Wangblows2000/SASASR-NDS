#ifndef W47_WMWORK_H
#define W47_WMWORK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

extern u8 *gMBParentWork;

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
BOOL IsChildAidValid(u32 idx);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif
#endif

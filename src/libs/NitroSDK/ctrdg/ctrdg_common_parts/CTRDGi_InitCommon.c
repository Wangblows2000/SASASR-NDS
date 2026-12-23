#include <nitro/types.h>
#include "base.h"

extern u32 CTRDGi_Work;
extern struct {
    u8 _0[6];
    u16 f6;
} CTRDGi_EnableFlag;

void CpuSet(const void *src, void *dst, u32 ctrl);
u16 OS_GetLockID(void);

#pragma thumb on
void CTRDGi_InitCommon(void) {
    u32 zero = 0;

    CpuSet(&zero, &CTRDGi_Work, 0x05000001);
    CTRDGi_EnableFlag.f6 = OS_GetLockID();
}
#pragma thumb reset

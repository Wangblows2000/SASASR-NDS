#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

void DWC_Free(s32 a, u32 b, s32 c);
void MIi_CpuClear32(s32 v, void *dst, u32 size);

void DWCi_ClearGameMatchKeys(void) {
    s32 i;
    for (i = 0; i < 0x9a; i++) {
        if (sGameMatchKeys_dwc_match[i].unk4 != 0) {
            DWC_Free(4, sGameMatchKeys_dwc_match[i].unk4, 0);
        }
    }
    MIi_CpuClear32(0, sGameMatchKeys_dwc_match, sizeof(sGameMatchKeys_dwc_match));
}

#pragma thumb reset

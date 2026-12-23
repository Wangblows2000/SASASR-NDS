#include <nitro/types.h>

#pragma thumb on

u32 DWC_GetAIDBitmap(void);
s32 DWCi_CloseConnectionHardByAid(u32 id);

void DWCi_CloseConnectionsNotInBitmap(u32 mask) {
    u32 cur = DWC_GetAIDBitmap();
    u32 diff = cur & (cur ^ mask);
    u8 i;
    if (diff != 0) {
        for (i = 0; i < 0x20; i++) {
            if ((1 << i) & diff) {
                DWCi_CloseConnectionHardByAid(i);
            }
        }
    }
}

#pragma thumb reset

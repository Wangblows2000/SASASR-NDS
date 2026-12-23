#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[2];
    s32 f4;
} UnkStruct_02091a04;

extern void *sConnections_dwc_main[0x20];

UnkStruct_02091a04 *gt2GetConnectionData(void *p);

BOOL DWCi_IsAidConnected(u32 id) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (sConnections_dwc_main[i] != NULL && id == gt2GetConnectionData(sConnections_dwc_main[i])->f1) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

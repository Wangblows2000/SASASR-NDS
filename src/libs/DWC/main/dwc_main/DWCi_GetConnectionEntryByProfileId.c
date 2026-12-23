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
void *DWCi_GetConnectionEntry(s32 i);

void *DWCi_GetConnectionEntryByProfileId(s32 v) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (sConnections_dwc_main[i] != NULL && v == gt2GetConnectionData(sConnections_dwc_main[i])->f4) {
            return DWCi_GetConnectionEntry(i);
        }
    }
    return NULL;
}

#pragma thumb reset

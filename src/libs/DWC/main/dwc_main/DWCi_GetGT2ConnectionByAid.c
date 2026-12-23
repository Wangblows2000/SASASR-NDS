#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[2];
    s32 f4;
} UnkStruct_02091a04;

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_02120454;

extern UnkStruct_02120454 sWork_dwc_main;
extern void *sConnections_dwc_main[0x20];

UnkStruct_02091a04 *gt2GetConnectionData(void *p);

void *DWCi_GetGT2ConnectionByAid(u32 id) {
    s32 i;
    if (sWork_dwc_main.f4 == 0) {
        return NULL;
    }
    for (i = 0; i < 0x20; i++) {
        if (sConnections_dwc_main[i] != NULL && id == gt2GetConnectionData(sConnections_dwc_main[i])->f1) {
            return sConnections_dwc_main[i];
        }
    }
    return NULL;
}

#pragma thumb reset

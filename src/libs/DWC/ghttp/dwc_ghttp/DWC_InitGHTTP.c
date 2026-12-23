#include <nitro/types.h>

#pragma thumb on

typedef struct { void *head; s32 count; } UnkStruct_0212040c;
extern UnkStruct_0212040c sWork_dwc_ghttp;
void ghttpStartup(void);

BOOL DWC_InitGHTTP(void) {
    ghttpStartup();
    sWork_dwc_ghttp.count++;
    return TRUE;
}

#pragma thumb reset

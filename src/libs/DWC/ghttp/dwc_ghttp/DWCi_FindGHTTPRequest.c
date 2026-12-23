#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0208ef38 { u8 pad0[0x14]; s32 id; struct UnkStruct_0208ef38 *next; } UnkStruct_0208ef38;
extern UnkStruct_0208ef38 *sWork_dwc_ghttp;

UnkStruct_0208ef38 *DWCi_FindGHTTPRequest(s32 id) {
    UnkStruct_0208ef38 *p;
    p = sWork_dwc_ghttp;
    while (p != 0 && p->id != id) {
        p = p->next;
    }
    return p;
}

#pragma thumb reset

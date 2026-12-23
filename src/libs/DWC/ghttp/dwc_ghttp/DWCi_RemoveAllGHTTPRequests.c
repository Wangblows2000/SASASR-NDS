#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0208eeb0 {
    u32 w[4];
    void *unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;
void DWC_Free(u32, void *, u32);
extern UnkStruct_0208eeb0 *sWork_dwc_ghttp;

void DWCi_RemoveAllGHTTPRequests(void) {
    UnkStruct_0208eeb0 *p = sWork_dwc_ghttp;
    while (p) {
        UnkStruct_0208eeb0 *cur = p;
        p = p->next;
        if (cur->unk10) {
            DWC_Free(4, cur->unk10, 0);
        }
        DWC_Free(4, cur, 0);
    }
    sWork_dwc_ghttp = 0;
}

#pragma thumb reset

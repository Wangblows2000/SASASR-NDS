#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0208eeb0 {
    u32 w[4];
    u32 unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;
void DWC_Free(u32, void *, u32);
extern UnkStruct_0208eeb0 *sWork_dwc_ghttp;

void DWCi_RemoveGHTTPRequest(UnkStruct_0208eeb0 *node) {
    UnkStruct_0208eeb0 *p = sWork_dwc_ghttp;
    if (p == 0) {
        return;
    }
    if (p == node) {
        UnkStruct_0208eeb0 *next = p->next;
        DWC_Free(4, p, 0);
        sWork_dwc_ghttp = next;
        return;
    }
    while (p->next) {
        if (p->next != node) {
            p = p->next;
        } else {
            UnkStruct_0208eeb0 *q = *(UnkStruct_0208eeb0 *volatile *)&p->next;
            p->next = q->next;
            DWC_Free(4, q, 0);
            return;
        }
    }
}

#pragma thumb reset

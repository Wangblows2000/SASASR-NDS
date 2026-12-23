#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 w[4]; } UnkHdr_0208eeb0;
typedef struct UnkStruct_0208eeb0 {
    UnkHdr_0208eeb0 hdr;
    u32 unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;
void *DWC_Alloc(u32, u32);
extern UnkStruct_0208eeb0 *sWork_dwc_ghttp;

UnkStruct_0208eeb0 *DWCi_AddGHTTPRequest(UnkHdr_0208eeb0 *src) {
    UnkStruct_0208eeb0 *p = DWC_Alloc(4, 0x1c);
    if (p == 0) {
        return 0;
    }
    p->hdr = *src;
    p->next = 0;
    p->unk10 = 0;
    if (sWork_dwc_ghttp == 0) {
        sWork_dwc_ghttp = p;
        return p;
    } else {
        p->next = sWork_dwc_ghttp;
        sWork_dwc_ghttp = p;
        return p;
    }
}

#pragma thumb reset

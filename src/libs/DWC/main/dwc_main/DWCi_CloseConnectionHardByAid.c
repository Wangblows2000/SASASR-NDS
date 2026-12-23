#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

typedef struct {
    u8 pad[0x16];
    u8 unk16;
} UnkStruct_02099a00;

BOOL DWCi_IsError(void);
void *DWCi_GetGT2ConnectionByAid(u32 id);
UnkStruct_02099a00 *DWCi_NodeInfoList_GetByAid(u32 id);
void DWCi_ProcessConnectionClosed(s32 a, s32 b, s32 c, u32 d);
void gt2CloseConnectionHard(void *p);

s32 DWCi_CloseConnectionHardByAid(u32 id) {
    void *p;
    UnkStruct_02099a00 *q;
    if (sWork_dwc_main.p == NULL || DWCi_IsError() ||
        (sWork_dwc_main.p->state != 4 && sWork_dwc_main.p->state != 5)) {
        return -1;
    }
    p = DWCi_GetGT2ConnectionByAid(id);
    if (p == NULL) {
        q = DWCi_NodeInfoList_GetByAid(id);
        if (q == NULL) {
            return -2;
        }
        DWCi_ProcessConnectionClosed(0, 0, 1, q->unk16);
        return 0;
    }
    gt2CloseConnectionHard(p);
    return 0;
}

#pragma thumb reset

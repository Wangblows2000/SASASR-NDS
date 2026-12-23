#include <nitro/types.h>

#pragma thumb on

void *DWCi_GetGT2ConnectionByAid(u8 aid);
BOOL DWCi_FlushSendQueue(void);
s32 gt2Send(void *p, const void *buf, s32 size, s32 flag);
BOOL DWCi_PushSendQueue(u32 a, const void *src, s32 size);
void DWCi_SetError(s32 kind, s32 code);

void DWCi_SendGt2(u8 aid, const void *buf, s32 size, s32 flag) {
    void *p = DWCi_GetGT2ConnectionByAid(aid);
    if (flag) {
        if (!DWCi_FlushSendQueue() || gt2Send(p, buf, size, flag)) {
            if (!DWCi_PushSendQueue((u32)p, buf, size)) {
                DWCi_SetError(6, -0x17d5e);
            }
        }
    } else {
        gt2Send(p, buf, size, flag);
    }
}

#pragma thumb reset

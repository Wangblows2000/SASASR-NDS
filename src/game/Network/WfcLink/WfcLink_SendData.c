#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 type : 8;
    u32 f8 : 4;
    u32 f12 : 4;
    u32 size : 16;
} UnkHdr_02043b38;

typedef struct {
    u16 f0;
    u16 size;
    UnkHdr_02043b38 hdr;
    u8 data[1];
} UnkMsg_02043b38;

UnkMsg_02043b38 *NetLink_NewDataMessage(u8 *o, u32 size, u32 b);
u32 NetSession_GetLocalPlayer(void *p);
u32 NetSession_GetRemotePlayerMask(void *p);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
BOOL NetLink_PostMessage(u8 *o, void *msg, s32 max);

void WfcLink_SendData(u8 *o, const void *src, u32 len, s32 max)
{
    UnkMsg_02043b38 *m = NetLink_NewDataMessage(o, 0xc, len + 4);
    UnkHdr_02043b38 *h = &m->hdr;
    h->type = 0x37;
    h->size = len + 4;
    h->f8 = NetSession_GetLocalPlayer(*(void **)(o + 4));
    h->f12 = NetSession_GetRemotePlayerMask(*(void **)(o + 4));
    MI_CpuCopy8(src, h + 1, len);
    NetLink_PostMessage(o, m, max);
}

#pragma thumb reset

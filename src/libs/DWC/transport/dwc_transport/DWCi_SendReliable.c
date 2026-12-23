#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

W33Conn *DWCi_GetTransConnection(u8 aid);
BOOL DWCi_IsSendableReliable(u8 aid, s32 type);
void DWCi_EncodeTransHeader(W33Hdr *hdr, s32 type, s32 size);
void DWCi_SendGt2(u8 aid, const void *buf, s32 size, s32 flag);
s32 DWCi_GetFreeSendBufSize(u8 aid);

BOOL DWCi_SendReliable(s32 type, u8 aid, void *buf, s32 size) {
    W33Conn *c;
    s32 n;
    u32 total;
    W33Hdr hdr;

    c = DWCi_GetTransConnection(aid);
    if (!DWCi_IsSendableReliable(aid, type)) {
        return FALSE;
    }
    c->busy = 1;
    c->buf = buf;
    c->done = 0;
    c->total = size;
    DWCi_EncodeTransHeader(&hdr, type, size);
    DWCi_SendGt2(aid, &hdr, 8, 1);
    n = sTransWork_dwc_transport->maxSize;
    if (size <= n) {
        n = size;
    }
    if (n > DWCi_GetFreeSendBufSize(aid)) {
        return TRUE;
    }
    DWCi_SendGt2(aid, buf, n, 1);
    c->done += n;
    total = c->total;
    if (c->done == total) {
        c->busy = 0;
        c->buf = NULL;
        c->done = 0;
        c->total = 0;
        if (sTransWork_dwc_transport->sendCb && type == 1) {
            sTransWork_dwc_transport->sendCb(total, aid, sTransWork_dwc_transport->sendArg);
        }
    }
    return TRUE;
}

#pragma thumb reset

#include <nitro/types.h>
#include "libs/DWC/ranking/dwc_ranksession.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/ranking/dwc_gamestats2.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkRaw_0208f470 UnkRaw_0208f470;

struct UnkRaw_0208f470 { u8 b[0x10]; };

#pragma thumb on

void DWCi_RankingSessionInitialize(BOOL v, u8 *cfg) {
    s32 mode;
    switch (v) {
    default:
        mode = 0;
        break;
    case FALSE:
        mode = 1;
        break;
    }
    DWCi_Gamestats2Initialize(mode, cfg);
}

void DWCi_RankingSessionProcess(void) {
    DWCi_Gamestats2Process();
}

void DWCi_RankingSessionCancel(void) {
    DWCi_Gamestats2Cancel();
}

void DWCi_RankingSessionShutdown(void) {
    DWCi_Gamestats2Shutdown();
}

void DWCi_RankingSessionGetResponse(void) {
    ((s32 (*)())DWCi_Gamestats2GetResponse)();
}

s32 DWCi_RankingSessionPutAsync(u32 a0, u32 a1, u32 a2, u32 a3, const void *src, u32 len) {
    DWCRankingRequestHeader hdr;
    u8 *buf;
    s32 r;
    hdr.category = a0;
    hdr.region = a2;
    hdr.scoreOrMode = a3;
    hdr.size = len;
    buf = ((void * (*)(u32, u32))DWC_Alloc)(7, len + 0x10);
    if (buf == 0) {
        return 2;
    }
    *(UnkRaw_0208f470 *)buf = *(UnkRaw_0208f470 *)&hdr;
    memcpy(buf + 0x10, src, len);
    r = DWCi_Gamestats2RequestAsync((s32)data_0210eb68, a1, (s32)buf, len + 0x10, 0);
    ((void (*)(u32, void *, u32))DWC_Free)(7, buf, 0);
    return r;
}

s32 DWCi_RankingSessionGetAsync(u32 a0, u32 a1, u32 a2, u32 a3, const UnkMsg_0208f4dc *pmsg) {
    UnkMsg_0208f4dc msg = *pmsg;
    DWCRankingRequestHeader hdr;
    u8 *buf;
    s32 r;
    hdr.size = msg.len;
    hdr.region = a3;
    hdr.category = a1;
    hdr.scoreOrMode = a0;
    buf = ((void * (*)(u32, u32))DWC_Alloc)(7, msg.len + 0x10);
    if (buf == 0) {
        return 2;
    }
    *(UnkRaw_0208f470 *)buf = *(UnkRaw_0208f470 *)&hdr;
    memcpy(buf + 0x10, msg.data, msg.len);
    r = DWCi_Gamestats2RequestAsync((s32)data_0210eb80, a2, (s32)buf, msg.len + 0x10, (s32)DWCi_RankingSessionCheckGetResponse);
    ((void (*)(u32, void *, u32))DWC_Free)(7, buf, 0);
    return r;
}

s32 DWCi_RankingSessionCheckGetResponse(void) {
    return 1;
}

#pragma thumb reset


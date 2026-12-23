#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 len;
} UnkHdr_0208f470;
typedef struct { u8 b[0x10]; } UnkRaw_0208f470;
typedef struct {
    u32 len;
    u8 data[0x10c];
} UnkMsg_0208f4dc;
void *DWC_Alloc(u32, u32);
void DWC_Free(u32, void *, u32);
void memcpy(void *, const void *, u32);
s32 DWCi_Gamestats2RequestAsync(void *, u32, void *, u32, void *);
void DWCi_RankingSessionCheckGetResponse(void);
extern u8 data_0210eb80[];

s32 DWCi_RankingSessionGetAsync(u32 a0, u32 a1, u32 a2, u32 a3, const UnkMsg_0208f4dc *pmsg) {
    UnkMsg_0208f4dc msg = *pmsg;
    UnkHdr_0208f470 hdr;
    u8 *buf;
    s32 r;
    hdr.len = msg.len;
    hdr.unk0 = a3;
    hdr.unk4 = a1;
    hdr.unk8 = a0;
    buf = DWC_Alloc(7, msg.len + 0x10);
    if (buf == 0) {
        return 2;
    }
    *(UnkRaw_0208f470 *)buf = *(UnkRaw_0208f470 *)&hdr;
    memcpy(buf + 0x10, msg.data, msg.len);
    r = DWCi_Gamestats2RequestAsync(data_0210eb80, a2, buf, msg.len + 0x10, DWCi_RankingSessionCheckGetResponse);
    DWC_Free(7, buf, 0);
    return r;
}

#pragma thumb reset

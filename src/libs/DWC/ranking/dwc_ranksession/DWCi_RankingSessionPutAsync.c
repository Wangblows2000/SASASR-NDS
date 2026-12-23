#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 len;
} UnkHdr_0208f470;
typedef struct { u8 b[0x10]; } UnkRaw_0208f470;
void *DWC_Alloc(u32, u32);
void DWC_Free(u32, void *, u32);
void memcpy(void *, const void *, u32);
s32 DWCi_Gamestats2RequestAsync(void *, u32, void *, u32, u32);
extern u8 data_0210eb68[];

s32 DWCi_RankingSessionPutAsync(u32 a0, u32 a1, u32 a2, u32 a3, const void *src, u32 len) {
    UnkHdr_0208f470 hdr;
    u8 *buf;
    s32 r;
    hdr.unk4 = a0;
    hdr.unk0 = a2;
    hdr.unk8 = a3;
    hdr.len = len;
    buf = DWC_Alloc(7, len + 0x10);
    if (buf == 0) {
        return 2;
    }
    *(UnkRaw_0208f470 *)buf = *(UnkRaw_0208f470 *)&hdr;
    memcpy(buf + 0x10, src, len);
    r = DWCi_Gamestats2RequestAsync(data_0210eb68, a1, buf, len + 0x10, 0);
    DWC_Free(7, buf, 0);
    return r;
}

#pragma thumb reset

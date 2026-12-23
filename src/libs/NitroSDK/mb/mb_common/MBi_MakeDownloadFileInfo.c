#include <nitro/types.h>

#pragma thumb on

extern u32 sSegmentType_mb_common[3];
void MBi_MakeSegmentInfo(const void *hdr, const u32 *kind, void *seg, u32 *addr);
void MI_CpuCopy8(const void *src, void *dst, u32 len);

typedef struct {
    u32 entry9;
    u32 entry7;
    u32 pad8;
    u8 seg[3][0x10];
} UnkStruct_020d2640;

void MBi_MakeDownloadFileInfo(UnkStruct_020d2640 *dst, const u8 *hdr) {
    u32 addr = 0x022c0000;
    s32 i;
    dst->entry9 = *(const u32 *)(hdr + 0x24);
    dst->entry7 = *(const u32 *)(hdr + 0x34);
    {
        const u32 *k = sSegmentType_mb_common;
        u8 *seg = dst->seg[0];
        for (i = 0; i < 3; i++) {
            MBi_MakeSegmentInfo(hdr, k, seg, &addr);
            seg += 0x10;
            k++;
        }
    }
    dst++;
    MI_CpuCopy8(hdr + 0x160, dst, 0x88);
}

#pragma thumb reset

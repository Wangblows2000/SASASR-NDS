#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

BOOL func_020d2914(s32 seg, u32 addr, u32 len);

BOOL func_020d2788(MbBlkInfo_w48 *info, MbFileHdr_w48 *hdr) {
    u16 *blk = info->blk;
    u32 sum = 0;
    u8 i;
    if (hdr == NULL) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        info->ofs[i] = sum;
        sum += hdr->seg[i].size;
    }
    blk[0] = 0;
    for (i = 0; i < 3; i++) {
        u16 nb;
        MbSeg_w48 *seg = &hdr->seg[i];
        nb = blk[i] + (u16)((seg->size + *(u32 *)(data_02129600 + 0x1318) - 1) / *(u32 *)(data_02129600 + 0x1318));
        if (!func_020d2914(i, seg->load, seg->size)) {
            return FALSE;
        }
        if (i < 2) {
            blk[i + 1] = nb;
        } else {
            info->blk[3] = nb;
        }
    }
    return TRUE;
}

#pragma thumb reset

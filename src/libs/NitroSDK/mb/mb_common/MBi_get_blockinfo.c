#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

BOOL MBi_get_blockinfo(MbBlk_w48 *out, MbBlkInfo_w48 *info, u32 blk, MbFileHdr_w48 *hdr) {
    MbSeg_w48 *seg;
    u32 o;
    s8 i;
    if (blk >= info->blk[3]) {
        return FALSE;
    }
    for (i = 2; i >= 0; i--) {
        if (blk >= info->blk[i]) {
            break;
        }
    }
    if (i < 0) {
        return FALSE;
    }
    blk -= info->blk[i];
    o = blk * *(u32 *)(gMBParentWork + 0x1318);
    seg = &hdr->seg[i];
    out->size = seg->size - o;
    if (out->size > *(u32 *)(gMBParentWork + 0x1318)) {
        out->size = *(u32 *)(gMBParentWork + 0x1318);
    }
    out->ofs = o + info->ofs[i];
    out->addr = o + seg->addr;
    out->seg = i;
    return TRUE;
}

#pragma thumb reset

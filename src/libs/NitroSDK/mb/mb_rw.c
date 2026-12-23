#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_rw.h"
#include "engine/Audio/iSAL1_Streamer_DS.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_02129668 UnkStruct_02129668;

struct UnkStruct_02129668 {
    u32 pad0;
    u8 *recv;
    u32 size;
    s32 max;
};

#pragma thumb on

void MBi_SetChildMPMaxSize(s32 p0) {
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0x8) = (u32)((u8 *)p0 + -0x2);
    s32 t0 = _s32_div_f(0x1e, (s32)((u8 *)p0 + -0x2));
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0xc) = t0;
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0x10) = 0x1e;
}

void MBi_SetParentPieceBuffer(s32 p0) {
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0x4) = p0;
    MI_CpuFill8((void *)p0, 0, 0x21c);
}

void MBi_ClearParentPieceBuffer(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sPieceWork_mb_rw + 0x4);
    if (t0 != 0) {
        MI_CpuFill8((void *)(t0 + ((s32)((u8 *)p0 + -0x1) << 5)), 0, 0x1e);
        *(u32 *)((u8 *)(*(u32 *)((u8 *)sPieceWork_mb_rw + 0x4) + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x1e0) = 0;
    }
}

u8 *MBi_MakeParentSendBuffer(const MBCommParentBlockHeader *src, u8 *dst) {
    u8 *p = dst;
    *p++ = src->type;
    switch (src->type) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        break;
    case 4:
        *p++ = src->fileId;
        *p++ = (src->fileId & 0xff00) >> 8;
        *p++ = src->blockNo;
        *p++ = (src->blockNo & 0xff00) >> 8;
        break;
    default:
        return NULL;
    }
    return p;
}

u8 *MBi_SetRecvBufferFromChild(u8 *src, u8 *dst, u16 aid) {
    u8 *r;
    switch (dst[0] = src[0]) {
    case 7:
        if (IsGetAllRequestData(aid)) {
            return (*(UnkStruct_02129668 *)sPieceWork_mb_rw).recv + (aid - 1) * 32;
        }
        dst[2] = src[1];
        if (dst[2] > (*(UnkStruct_02129668 *)sPieceWork_mb_rw).max) {
            return NULL;
        }
        MI_CpuCopy8(src + 2, dst + 3, (*(UnkStruct_02129668 *)sPieceWork_mb_rw).size);
        r = MBi_ReceiveRequestDataPiece(dst, aid);
        break;
    case 8:
        r = src + 3;
        *(u16 *)(dst + 2) = src[1];
        *(u16 *)(dst + 2) = *(volatile u16 *)(dst + 2) | (u16)((src[2] << 8) & 0xff00);
        break;
    case 9:
        r = src + 3;
        *(u16 *)(dst + 2) = src[1];
        *(u16 *)(dst + 2) = *(volatile u16 *)(dst + 2) | (u16)((src[2] << 8) & 0xff00);
        MI_CpuCopy8(r, dst + 4, (*(UnkStruct_02129668 *)sPieceWork_mb_rw).size);
        r += (*(UnkStruct_02129668 *)sPieceWork_mb_rw).size;
        break;
    default:
        return NULL;
    }
    return r;
}

u8 *MBi_ReceiveRequestDataPiece(u8 *dst, u16 aid) {
    u32 off;
    u8 n;
    if ((*(UnkStruct_02129668 *)sPieceWork_mb_rw).recv == NULL) {
        return NULL;
    }
    n = dst[2];
    if (n > (*(UnkStruct_02129668 *)sPieceWork_mb_rw).max) {
        return NULL;
    }
    off = (aid - 1) * 32;
    MI_CpuCopy8(dst + 3, (*(UnkStruct_02129668 *)sPieceWork_mb_rw).recv + off + n * (*(UnkStruct_02129668 *)sPieceWork_mb_rw).size, (*(UnkStruct_02129668 *)sPieceWork_mb_rw).size);
    *(u32 *)((*(UnkStruct_02129668 *)sPieceWork_mb_rw).recv + 0x1e0 + (aid - 1) * 4) |= 1 << n;
    if (IsGetAllRequestData(aid)) {
        return (*(UnkStruct_02129668 *)sPieceWork_mb_rw).recv + off;
    }
    return NULL;
}

BOOL IsGetAllRequestData(u16 aid) {
    u16 i;
    for (i = 0; i < (*(UnkStruct_02129668 *)sPieceWork_mb_rw).max; i++) {
        if (!((1 << i) & *(u32 *)((*(UnkStruct_02129668 *)sPieceWork_mb_rw).recv + (aid - 1) * 4 + 0x1e0))) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset


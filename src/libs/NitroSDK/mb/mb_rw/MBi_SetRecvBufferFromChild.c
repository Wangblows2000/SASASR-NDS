#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 pad0;
    u8 *recv;
    u32 size;
    s32 max;
} UnkStruct_02129668;
extern UnkStruct_02129668 sPieceWork_mb_rw;

BOOL IsGetAllRequestData(u16 aid);
u8 *MBi_ReceiveRequestDataPiece(u8 *dst, u16 aid);
void MI_CpuCopy8(const void *src, void *dst, u32 len);

u8 *MBi_SetRecvBufferFromChild(u8 *src, u8 *dst, u16 aid) {
    u8 *r;
    switch (dst[0] = src[0]) {
    case 7:
        if (IsGetAllRequestData(aid)) {
            return sPieceWork_mb_rw.recv + (aid - 1) * 32;
        }
        dst[2] = src[1];
        if (dst[2] > sPieceWork_mb_rw.max) {
            return NULL;
        }
        MI_CpuCopy8(src + 2, dst + 3, sPieceWork_mb_rw.size);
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
        MI_CpuCopy8(r, dst + 4, sPieceWork_mb_rw.size);
        r += sPieceWork_mb_rw.size;
        break;
    default:
        return NULL;
    }
    return r;
}

#pragma thumb reset

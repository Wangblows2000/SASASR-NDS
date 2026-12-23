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
void MI_CpuCopy8(const void *src, void *dst, u32 len);

u8 *MBi_ReceiveRequestDataPiece(u8 *dst, u16 aid) {
    u32 off;
    u8 n;
    if (sPieceWork_mb_rw.recv == NULL) {
        return NULL;
    }
    n = dst[2];
    if (n > sPieceWork_mb_rw.max) {
        return NULL;
    }
    off = (aid - 1) * 32;
    MI_CpuCopy8(dst + 3, sPieceWork_mb_rw.recv + off + n * sPieceWork_mb_rw.size, sPieceWork_mb_rw.size);
    *(u32 *)(sPieceWork_mb_rw.recv + 0x1e0 + (aid - 1) * 4) |= 1 << n;
    if (IsGetAllRequestData(aid)) {
        return sPieceWork_mb_rw.recv + off;
    }
    return NULL;
}

#pragma thumb reset

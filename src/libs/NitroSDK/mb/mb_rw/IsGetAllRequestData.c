#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 pad0;
    u8 *recv;
    u32 size;
    s32 max;
} UnkStruct_02129668;
extern UnkStruct_02129668 sPieceWork_mb_rw;

BOOL IsGetAllRequestData(u16 aid) {
    u16 i;
    for (i = 0; i < sPieceWork_mb_rw.max; i++) {
        if (!((1 << i) & *(u32 *)(sPieceWork_mb_rw.recv + (aid - 1) * 4 + 0x1e0))) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset

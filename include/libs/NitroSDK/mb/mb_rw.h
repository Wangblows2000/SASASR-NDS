#ifndef LIBS_NITROSDK_MB_MB_RW_H
#define LIBS_NITROSDK_MB_MB_RW_H

#include <nitro/types.h>
#include "base.h"

typedef struct MBCommParentBlockHeader MBCommParentBlockHeader;

struct MBCommParentBlockHeader {
    /* 000 */ u8 type;  /* MBCommType */
    /* 001 */ u8 pad_1;
    /* 002 */ u16 fileId;
    /* 004 */ u16 blockNo;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sPieceWork_mb_rw[];

void MBi_SetChildMPMaxSize(s32 p0);
void MBi_SetParentPieceBuffer(s32 p0);
void MBi_ClearParentPieceBuffer(s32 p0);
u8 *MBi_MakeParentSendBuffer(const MBCommParentBlockHeader *src, u8 *dst);
u8 *MBi_SetRecvBufferFromChild(u8 *src, u8 *dst, u16 aid);
u8 *MBi_ReceiveRequestDataPiece(u8 *dst, u16 aid);
BOOL IsGetAllRequestData(u16 aid);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_RW_H */

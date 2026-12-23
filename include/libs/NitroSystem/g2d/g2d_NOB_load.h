#ifndef LIBS_NITROSYSTEM_G2D_G2D_NOB_LOAD_H
#define LIBS_NITROSYSTEM_G2D_G2D_NOB_LOAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellDataBank NNSG2dCellDataBank;
typedef struct NNSG2dCellVramTransferData NNSG2dCellVramTransferData;
typedef struct NNSG2dVramTransferData NNSG2dVramTransferData;
typedef struct UnkStruct_020c120c UnkStruct_020c120c;

struct NNSG2dCellDataBank {
    /* 000 */ u16 numCells;
    /* 002 */ u16 cellBankAttr;  /* bit 0: cells have a bounding rectangle, 16 bytes each */
    /* 004 */ NNSG2dCellData *pCellDataArrayHead;  /* OAM attributes follow the cell array */
    /* 008 */ u32 mappingMode;  /* NNSG2dCharacterDataMapingType, not read here */
    /* 00c */ NNSG2dVramTransferData *pVramTransferData;  /* or 0 */
    /* 010 */ void *pStringBank;  /* not read here */
    /* 014 */ void *pExtendedData;  /* NNSG2dUserExDataBlock followed by NNSG2dUserExCellAttrBank, or 0 */
};

struct NNSG2dVramTransferData {
    /* 000 */ u32 szByteMax;
    /* 004 */ NNSG2dCellVramTransferData *pCellTransferDataArray;  /* offset from this struct */
};

struct UnkStruct_020c120c { u16 count; u16 flags; u8 *data; };

#ifdef __cplusplus
extern "C" {
#endif

void *GetPtrOamArrayHead_(const NNSG2dCellDataBank *p);
void UnPackExtendedData_(s32 p0);
s32 NNS_G2dGetUnpackedCellBank(s32 p0, u8 *p1);
void *NNS_G2dGetCellDataByIdx(UnkStruct_020c120c *p, u32 i);
void NNS_G2dUnpackNCE(NNSG2dCellDataBank *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_NOB_LOAD_H */

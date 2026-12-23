#ifndef LIBS_NITROSYSTEM_G2D_G2D_LOAD_H
#define LIBS_NITROSYSTEM_G2D_G2D_LOAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dBinaryFileHeader NNSG2dBinaryFileHeader;
typedef struct NNSG2dUserExCellAttr NNSG2dUserExCellAttr;
typedef struct NNSG2dUserExCellAttrBank NNSG2dUserExCellAttrBank;
typedef struct UnkStruct_020c1360_E UnkStruct_020c1360_E;

struct NNSG2dBinaryFileHeader {
    /* 000 */ u32 signature;
    /* 004 */ u16 byteOrder;
    /* 006 */ u16 version;
    /* 008 */ u32 fileSize;
    /* 00c */ u16 headerSize;  /* offset of the first block */
    /* 00e */ u16 dataBlocks;  /* number of blocks */
};

struct NNSG2dUserExCellAttr {
    /* 000 */ u32 *pAttr;
};

struct NNSG2dUserExCellAttrBank {
    /* 000 */ u16 numCells;
    /* 002 */ u16 numAttribute;  /* not read here */
    /* 004 */ NNSG2dUserExCellAttr *pCellAttrArray;
};

struct UnkStruct_020c1360_E {
    u32 key;
    u32 size;
};

#ifdef __cplusplus
extern "C" {
#endif

UnkStruct_020c1360_E *NNS_G2dFindBinaryBlock(NNSG2dBinaryFileHeader *s, u32 key);
void NNSi_G2dUnpackUserExCellAttrBank(NNSG2dUserExCellAttrBank *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_LOAD_H */

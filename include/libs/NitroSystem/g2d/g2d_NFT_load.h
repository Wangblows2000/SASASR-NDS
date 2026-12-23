#ifndef LIBS_NITROSYSTEM_G2D_G2D_NFT_LOAD_H
#define LIBS_NITROSYSTEM_G2D_G2D_NFT_LOAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dFontGlyph NNSG2dFontGlyph;
typedef struct NNSG3dResFileHeader NNSG3dResFileHeader;
typedef struct NNSG3dResMdl NNSG3dResMdl;
typedef struct UnkFinf_020c5724 UnkFinf_020c5724;

struct NNSG3dResFileHeader {
    /* 000 */ u32 sigVal;
    /* 004 */ u16 byteOrder;  /* 04..0b not read here */
    /* 006 */ u16 version;
    /* 008 */ u32 fileSize;
    /* 00c */ u16 headerSize;  /* offset of the block offset table */
    /* 00e */ u16 dataBlocks;  /* 1 in a BMD0 without textures */
};

struct NNSG3dResMdl {
    /* 000 */ u32 size;
    /* 004 */ u32 ofsSbc;
    /* 008 */ u32 ofsMat;
    /* 00c */ u32 ofsShp;
    /* 010 */ u32 ofsEvpMtx;
};

struct UnkFinf_020c5724 {
    u8 pad[8];
    NNSG2dFontGlyph *glyph;
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL NNSi_G2dGetUnpackedFont(NNSG3dResFileHeader *hdr, UnkFinf_020c5724 **pOut);
void NNSi_G2dUnpackNFT(NNSG3dResFileHeader *h);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_NFT_LOAD_H */

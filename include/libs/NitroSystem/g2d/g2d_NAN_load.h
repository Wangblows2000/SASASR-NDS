#ifndef LIBS_NITROSYSTEM_G2D_G2D_NAN_LOAD_H
#define LIBS_NITROSYSTEM_G2D_G2D_NAN_LOAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dAnimBankData NNSG2dAnimBankData;
typedef struct NNSG2dAnimFrameData NNSG2dAnimFrameData;
typedef struct NNSG2dAnimSequenceData NNSG2dAnimSequenceData;
typedef struct NNSG2dUserExAnimAttrBank NNSG2dUserExAnimAttrBank;
typedef struct NNSG2dUserExAnimFrameAttr NNSG2dUserExAnimFrameAttr;
typedef struct NNSG2dUserExAnimSequenceAttr NNSG2dUserExAnimSequenceAttr;

struct NNSG2dAnimBankData {
    /* 000 */ u16 numSequences;
    /* 002 */ u16 numTotalFrames;  /* not read here */
    /* 004 */ NNSG2dAnimSequenceData *pSequenceArrayHead;
    /* 008 */ NNSG2dAnimFrameData *pFrameArrayHead;
    /* 00c */ void *pAnimContents;
    /* 010 */ void *pStringBank;  /* not read here */
    /* 014 */ void *pExtendedData;  /* NNSG2dUserExDataBlock followed by NNSG2dUserExAnimAttrBank, or 0 */
};

struct NNSG2dUserExAnimAttrBank {
    /* 000 */ u16 numSequences;
    /* 002 */ u16 numAttribute;  /* not read here */
    /* 004 */ NNSG2dUserExAnimSequenceAttr *pAnmSeqAttrArray;
};

struct NNSG2dUserExAnimFrameAttr {
    /* 000 */ u32 *pAttr;
};

struct NNSG2dUserExAnimSequenceAttr {
    /* 000 */ u16 numFrames;
    /* 002 */ u16 pad_2;
    /* 004 */ u32 *pAttr;
    /* 008 */ NNSG2dUserExAnimFrameAttr *pAnmFrmAttrArray;
};

#ifdef __cplusplus
extern "C" {
#endif

s32 GetUnpackedAnimBankImpl_(s32 p0, u8 *p1);
s32 NNS_G2dGetUnpackedAnimBank(s32 p0, u8 *p1);
void NNS_G2dUnpackNAN(NNSG2dAnimBankData *h);
s32 NNS_G2dGetAnimSequenceByIdx(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_NAN_LOAD_H */

#ifndef LIBS_NITROSYSTEM_G2D_G2D_ANIMATION_H
#define LIBS_NITROSYSTEM_G2D_G2D_ANIMATION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"
#include "libs/NitroSystem/g3d/kernel.h"

typedef struct GfdFrmTexDumpSum GfdFrmTexDumpSum;
typedef struct GfdTexSlotPlan GfdTexSlotPlan;
typedef struct NNSG2dAnimController NNSG2dAnimController;
typedef struct NNSG2dAnimDataSRT NNSG2dAnimDataSRT;
typedef struct NNSG2dAnimDataT NNSG2dAnimDataT;
typedef struct NNSG2dAnimFrameData NNSG2dAnimFrameData;
typedef struct NNSG2dAnimSequenceData NNSG2dAnimSequenceData;
typedef struct NNSG2dAnmCallbackFunctor NNSG2dAnmCallbackFunctor;
typedef struct NNSG2dBinaryBlockHeader NNSG2dBinaryBlockHeader;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellDataWithBR NNSG2dCellDataWithBR;
typedef struct NNSG2dUserExDataBlock NNSG2dUserExDataBlock;
typedef struct NNSiGfdFrmPlttVramMan NNSiGfdFrmPlttVramMan;
typedef struct NNSiGfdLnkRegion NNSiGfdLnkRegion;

#define FRMHEAP_SIGNATURE     0x46524d48   /* "FRMH" */
#define NNS_FND_HEAP_OPT_0_CLEAR 1         /* clear memory with 0 on allocation */
#define MBLOCK_FREE_SIGNATURE 0x4652       /* "FR" */
#define MBLOCK_USED_SIGNATURE 0x5544       /* "UD" */
#define MIN_EXPHEAP_SIZE      0x4c         /* head 24 + exp head 14 + block head 10 + 4 */
#define MIN_FRMHEAP_SIZE      0x30
#define NNS_G2D_BLKSIG_ANIMBANK   0x41424e4b /* ABNK */
#define NNS_G2D_BLKSIG_CELLBANK   0x4345424b /* CEBK */
#define NNS_G2D_BLKSIG_CHAR_DATA  0x43484152 /* CHAR */
#define NNS_G2D_BLKSIG_CHAR_POS   0x43504f53 /* CPOS, tested by CharInfo_ctor */
#define NNS_G2D_BLKSIG_PLTT_DATA  0x504c5454 /* PLTT */
#define NNS_G2D_BLKSIG_PLTT_CMP   0x50434d50 /* PCMP */
#define NNS_G2D_BLKSIG_SCRN_DATA  0x5343524e /* SCRN */
#define NNS_G2D_CELLBK_ATTR_CELLWITHBR 1
#define NNS_G2D_VRAM_ADDR_NONE 0xffffffff /* not loaded */
#define NNS_G2D_OAM_AFFINE_IDX_NONE 0xfffe /* no affine entry / no space */
#define NNS_G2D_OAM_OWNER_NONE      0xffff
#define NNS_G2D_OAM_HIDDEN          0xc0   /* attr0: y = 192, below the screen */

typedef enum NNSG2dAnimationPlayMode {
    NNS_G2D_ANIMATIONPLAYMODE_INVALID = 0,
    NNS_G2D_ANIMATIONPLAYMODE_FORWARD = 1,
    NNS_G2D_ANIMATIONPLAYMODE_FORWARD_LOOP = 2,
    NNS_G2D_ANIMATIONPLAYMODE_REVERSE = 3,
    NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP = 4,
    NNS_G2D_ANIMATIONPLAYMODE_MAX = 5
} NNSG2dAnimationPlayMode;

typedef enum NNSG2dAnimationElement {
    NNS_G2D_ANIMELEMENT_INDEX = 0,
    NNS_G2D_ANIMELEMENT_INDEX_SRT = 1,
    NNS_G2D_ANIMELEMENT_INDEX_T = 2
} NNSG2dAnimationElement;

typedef enum NNS_G2D_VRAM_TYPE {
    NNS_G2D_VRAM_TYPE_3DMAIN = 0,
    NNS_G2D_VRAM_TYPE_2DMAIN = 1,
    NNS_G2D_VRAM_TYPE_2DSUB = 2,
    NNS_G2D_VRAM_TYPE_MAX = 3
} NNS_G2D_VRAM_TYPE;

typedef enum NNSG2dAnmCallbackType {
    NNS_G2D_ANMCALLBACKTYPE_NONE = 0,
    NNS_G2D_ANMCALLBACKTYPE_LAST_FRM = 1,
    NNS_G2D_ANMCALLBACKTYPE_SPEC_FRM = 2,
    NNS_G2D_ANMCALLBACKTYPE_EVER_FRM = 3
} NNSG2dAnmCallbackType;

typedef void (*NNSG2dAnmCallBackPtr)(u32 param, fx32 currentTime);

struct NNSG2dAnmCallbackFunctor {
    /* 000 */ NNSG2dAnmCallbackType type;
    /* 004 */ u32 param;
    /* 008 */ NNSG2dAnmCallBackPtr pFunc;  /* gets the frame index instead of the time for types 2 and 3 */
    /* 00c */ u16 frameIdx;
    /* 00e */ u16 pad_e;
};

struct NNSG2dAnimController {
    /* 000 */ NNSG2dAnimFrameData *pCurrent;
    /* 004 */ NNSG2dAnimFrameData *pActiveCurrent;  /* last current frame with a duration other than 0 */
    /* 008 */ BOOL bReverse;  /* flipped at each end by the reverse play modes */
    /* 00c */ BOOL bActive;
    /* 010 */ fx32 currentTime;  /* inside the current frame */
    /* 014 */ fx32 speed;  /* 1000 = normal; negative plays backwards */
    /* 018 */ NNSG2dAnimationPlayMode overriddenPlayMode;  /* 0 = use the one of the sequence */
    /* 01c */ const NNSG2dAnimSequenceData *pAnimSequence;
    /* 020 */ NNSG2dAnmCallbackFunctor callbackFunctor;
};

struct GfdFrmTexDumpSum {
    /* 000 */ u32 szFree;
    /* 004 */ u32 szTotal;
};

struct GfdTexSlotPlan {
    /* 000 */ u32 szRest;  /* starts at 20000 */
    /* 004 */ u32 szNrm;  /* taken for normal textures */
    /* 008 */ u32 sz4x4;  /* taken for 4x4 textures (slots 0 and 2 only) */
};

struct NNSG2dAnimDataSRT {
    /* 000 */ u16 index;  /* cell */
    /* 002 */ u16 rotZ;  /* 10000 = full turn */
    /* 004 */ fx32 sx;
    /* 008 */ fx32 sy;
    /* 00c */ s16 px;
    /* 00e */ s16 py;
};

struct NNSG2dAnimDataT {
    /* 000 */ u16 index;
    /* 002 */ u16 pad_2;
    /* 004 */ s16 px;
    /* 006 */ s16 py;
};

struct NNSG2dAnimFrameData {
    /* 000 */ void *pContent;  /* NNSG2dAnimData, NNSG2dAnimDataSRT or NNSG2dAnimDataT */
    /* 004 */ u16 frames;  /* duration */
    /* 006 */ u16 pad_6;
};

struct NNSG2dAnimSequenceData {
    /* 000 */ u16 numFrames;
    /* 002 */ u16 loopStartFrameIdx;
    /* 004 */ u32 animType;  /* bits 0..15 NNSG2dAnimationElement, 16..31 NNSG2dAnimationType */
    /* 008 */ NNSG2dAnimationPlayMode playMode;
    /* 00c */ NNSG2dAnimFrameData *pAnmFrameArray;
};

struct NNSG2dBinaryBlockHeader {
    /* 000 */ u32 kind;
    /* 004 */ u32 size;  /* with this header */
};

struct NNSG2dCellDataWithBR {
    /* 000 */ NNSG2dCellData cellData;
    /* 008 */ s16 maxX;  /* bounding rectangle, not read here */
    /* 00a */ s16 maxY;
    /* 00c */ s16 minX;
    /* 00e */ s16 minY;
};

struct NNSG2dUserExDataBlock {
    /* 000 */ u32 blkTypeID;
    /* 004 */ u32 blkSize;
};

struct NNSiGfdFrmPlttVramMan {
    /* 000 */ u32 addrHead;
    /* 004 */ u32 addrTail;
    /* 008 */ u32 szByteManaged;
};

struct NNSiGfdLnkRegion {
    /* 000 */ u32 start;
    /* 004 */ u32 end;
};

typedef NNSGfdTexKey (*NNSGfdFuncAllocTexVram)(u32 szByte, BOOL is4x4comp, u32 opt);

typedef int (*NNSGfdFuncFreeTexVram)(NNSGfdTexKey memKey);

typedef NNSGfdPlttKey (*NNSGfdFuncAllocPlttVram)(u32 szByte, BOOL is4pltt, u32 opt);

typedef int (*NNSGfdFuncFreePlttVram)(NNSGfdPlttKey plttKey);

typedef void (*NNSGfdFrmTexVramDumpCallBack)(int index, u32 addrHead, u32 addrTail, u32 szRegion, BOOL isActive, void *pUserData);

typedef void (*NNSGfdFrmPlttVramDumpCallBack)(u32 addrHead, u32 addrTail, u32 szFree, u32 szManaged);

typedef void (*NNSGfdLnkVramDumpCallBack)(u32 addr, u32 szByte, void *pUserData);

#ifdef __cplusplus
extern "C" {
#endif

void SequenceEdgeHandle_(NNSG2dAnimController *c);
s32 SetAnimCtrlCurrentFrameImpl_(u8 *p0, s32 p1);
s32 NNS_G2dGetAnimCtrlCurrentElement(u8 *p0);
BOOL NNS_G2dTickAnimCtrl(NNSG2dAnimController *c, fx32 frames);
s32 NNS_G2dSetAnimCtrlCurrentFrame(u8 *p0, s32 p1);
void NNS_G2dInitAnimCtrl(u8 *p0);
void NNS_G2dInitAnimCallBackFunctor(u8 *p0);
void NNS_G2dResetAnimCtrlState(NNSG2dAnimController *c);
void NNS_G2dBindAnimCtrl(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_ANIMATION_H */

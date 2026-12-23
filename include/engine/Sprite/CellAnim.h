#ifndef ENGINE_SPRITE_CELLANIM_H
#define ENGINE_SPRITE_CELLANIM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/g2d_Animation.h"
#include "libs/NitroSystem/g2d/g2d_SRTControl.h"

typedef struct CellAnim CellAnim;
typedef struct CellInfo CellInfo;
typedef struct NNSG2dAnimBankData NNSG2dAnimBankData;
typedef struct NNSG2dAnimController NNSG2dAnimController;
typedef struct NNSG2dCellAnimation NNSG2dCellAnimation;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellDataBank NNSG2dCellDataBank;
typedef struct NNSG2dSRTControl NNSG2dSRTControl;

struct NNSG2dCellAnimation {
    /* 000 */ NNSG2dAnimController animCtrl;
    /* 030 */ const NNSG2dCellData *pCurrentCell;
    /* 034 */ const NNSG2dCellDataBank *pCellDataBank;
    /* 038 */ s32 cellTransferStateHandle;  /* 1 = no VRAM transfer animation */
    /* 03c */ NNSG2dSRTControl srtCtrl;
};

struct CellAnim {
    /* 000 */ CellInfo *cellInfo;
    /* 004 */ const NNSG2dAnimBankData *animBank;
    /* 008 */ NNSG2dCellAnimation animation;  /* size 58; speed at +14 (this +1c), cell bank at +34, transfer handle +38 = -1 */
    /* 060 */ void *fileData;  /* new[]; freed by the destructor */
};

#ifdef __cplusplus
extern "C" {
#endif

CellAnim *CellAnim_ctor(CellAnim *p, void *b, CellInfo *c);
s32 CellAnim_dtor(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_CELLANIM_H */

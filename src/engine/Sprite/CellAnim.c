#include <nitro/types.h>
#include "engine/Sprite/CellAnim.h"
#include "engine/Sprite/CellInfo.h"
#include "libs/NitroSystem/g2d/g2d_CellAnimation.h"
#include "libs/NitroSystem/g2d/g2d_NAN_load.h"

#pragma thumb on

CellAnim *CellAnim_ctor(CellAnim *p, void *b, CellInfo *c) {
    p->cellInfo = c;
    p->animBank = NULL;
    ((void (*)(void *, void **))NNS_G2dGetUnpackedAnimBank)(b, (void **)&p->animBank);
    NNS_G2dInitCellAnimation(((u8 *)&p->animation), NNS_G2dGetAnimSequenceByIdx((u8 *)p->animBank, 0), (s32)c->cellBank);
    p->fileData = b;
    return p;
}

s32 _ZdaPv();

s32 CellAnim_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x60);
    if (t0 != 0) {
        if (t0 != 0) {
            _ZdaPv(t0);
            *(u32 *)((u8 *)p0 + 0x60) = 0;
        }
    }
    return (s32)p0;
}

#pragma thumb reset


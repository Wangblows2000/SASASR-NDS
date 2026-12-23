#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Load.h"

#pragma thumb on

UnkStruct_020c1360_E *NNS_G2dFindBinaryBlock(NNSG2dBinaryFileHeader *s, u32 key) {
    UnkStruct_020c1360_E *e = (UnkStruct_020c1360_E *)((u8 *)s + s->headerSize);
    u16 i;
    for (i = 0; i < s->dataBlocks; i++) {
        if (e->key == key) {
            return e;
        }
        e = (UnkStruct_020c1360_E *)((u8 *)e + e->size);
    }
    return 0;
}

#pragma opt_dead_assignments off

static inline void UnpackEntry_020c1390(NNSG2dUserExCellAttrBank *s, u32 idx) {
    *(u32 *)&s->pCellAttrArray[idx] = (u32)((u8 *)s + *(u32 *)&s->pCellAttrArray[idx]);
}

/* Turn the file offsets of the table into pointers. */
void NNSi_G2dUnpackUserExCellAttrBank(NNSG2dUserExCellAttrBank *s) {
    u16 i;
    s->pCellAttrArray = (NNSG2dUserExCellAttr *)((u32)s->pCellAttrArray + (u32)s);
    for (i = 0; i < s->numCells; i++) {
        UnpackEntry_020c1390(s, i);
    }
}

#pragma thumb reset
#pragma opt_dead_assignments reset


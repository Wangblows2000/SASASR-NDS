/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sObjVramMain[];
s32 ObjVramHeap_Free();
extern u8 sObjVramSub[];

void ObjVram_Free(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        ObjVramHeap_Free(sObjVramMain);
    }
    if ((2 & (s32)p0) != 0) {
        ObjVramHeap_Free(sObjVramSub, p1);
    }
}

#pragma thumb reset

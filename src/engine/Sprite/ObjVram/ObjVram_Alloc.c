/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sObjVramMain[];
s32 ObjVramHeap_Alloc();
extern u8 sObjVramSub[];

void ObjVram_Alloc(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        ObjVramHeap_Alloc(sObjVramMain, p1, 1);
        return;
    }
    ObjVramHeap_Alloc(sObjVramSub);
}

#pragma thumb reset

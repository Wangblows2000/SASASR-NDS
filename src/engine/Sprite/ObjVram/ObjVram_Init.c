/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sObjVramMain[];
s32 ObjVramHeap_Init();
extern u8 sObjVramSub[];

void ObjVram_Init(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        ObjVramHeap_Init(sObjVramMain);
    }
    if ((2 & (s32)p0) != 0) {
        ObjVramHeap_Init(sObjVramSub, p1);
    }
}

#pragma thumb reset

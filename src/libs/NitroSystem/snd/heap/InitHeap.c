/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_FndInitList();
s32 NewSection();

s32 InitHeap(u8 *p0, s32 p1) {
    NNS_FndInitList(((u8 *)p0 + 0x4), 0xc);
    *(u32 *)p0 = p1;
    s32 t0 = NewSection(p0);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

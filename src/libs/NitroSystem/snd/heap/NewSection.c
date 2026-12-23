/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_FndAllocFromFrmHeapEx();
s32 InitHeapSection();
s32 NNS_FndAppendListObject();

s32 NewSection(u8 *p0) {
    s32 t0 = NNS_FndAllocFromFrmHeapEx(*(u32 *)p0, 0x14, 4);
    if (t0 == 0) {
        return 0;
    }
    InitHeapSection(t0);
    NNS_FndAppendListObject(((u8 *)p0 + 0x4), t0);
    return 1;
}

#pragma thumb reset

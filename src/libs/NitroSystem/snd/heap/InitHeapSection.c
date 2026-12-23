/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_FndInitList();

void InitHeapSection(s32 p0) {
    NNS_FndInitList(p0, 0);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetHeap_Free();

void NetManager_DwcFree(void) {
    NetHeap_Free(*(u32 *)*(u32 *)data_027e018c);
}

#pragma thumb reset

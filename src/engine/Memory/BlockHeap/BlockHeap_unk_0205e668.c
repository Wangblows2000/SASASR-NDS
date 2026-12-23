/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 BlockHeap_Alloc();

void BlockHeap_unk_0205e668(void) {
    BlockHeap_Alloc();
}

#pragma thumb reset

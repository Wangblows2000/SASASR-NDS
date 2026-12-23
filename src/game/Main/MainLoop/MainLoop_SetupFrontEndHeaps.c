/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_SetSize();
s32 Heap_ApplySizes();

void MainLoop_SetupFrontEndHeaps(void) {
    Heap_SetSize(1, 0x89800);
    Heap_SetSize(2, 0x12c000);
    Heap_ApplySizes();
}

#pragma thumb reset

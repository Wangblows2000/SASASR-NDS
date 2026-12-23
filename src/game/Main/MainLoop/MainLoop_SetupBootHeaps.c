/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_SetSize();
s32 Heap_ApplySizes();

void MainLoop_SetupBootHeaps(void) {
    Heap_SetSize(1, 0x1bd000);
    Heap_SetSize(2, 0);
    Heap_ApplySizes();
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAsyncDrawBusy[];

void RenderList_OnAsyncDrawDone(void) {
    *(u32 *)sAsyncDrawBusy = 0;
}

#pragma thumb reset

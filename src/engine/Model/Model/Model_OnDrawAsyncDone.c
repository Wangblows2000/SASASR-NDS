/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRenderList[];
s32 RenderList_OnAsyncDrawDone();

void Model_OnDrawAsyncDone(void) {
    RenderList_OnAsyncDrawDone(*(u32 *)gRenderList);
}

#pragma thumb reset

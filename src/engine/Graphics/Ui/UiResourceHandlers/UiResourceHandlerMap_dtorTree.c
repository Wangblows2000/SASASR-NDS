/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiResourceHandlerMap_DestroyNodes();

s32 UiResourceHandlerMap_dtorTree(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        UiResourceHandlerMap_DestroyNodes(p0, t0);
    }
    return (s32)p0;
}

#pragma thumb reset

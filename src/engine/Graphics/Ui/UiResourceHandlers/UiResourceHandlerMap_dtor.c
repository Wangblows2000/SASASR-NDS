/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiResourceHandlerMap_dtorTree();

s32 UiResourceHandlerMap_dtor(s32 p0) {
    UiResourceHandlerMap_dtorTree();
    return (s32)p0;
}

#pragma thumb reset

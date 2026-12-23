/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_dtorBase();

s32 DirectionalLight_dtor(s32 p0) {
    Entity_dtorBase();
    return (s32)p0;
}

#pragma thumb reset

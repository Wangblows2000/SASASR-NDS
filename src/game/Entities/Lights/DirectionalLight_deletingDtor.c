/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_dtorBase();
s32 _ZdlPv();

s32 DirectionalLight_deletingDtor(s32 p0) {
    Entity_dtorBase();
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

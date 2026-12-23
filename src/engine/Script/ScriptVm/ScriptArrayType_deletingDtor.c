/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptTypeHandler_dtorBase();
s32 _ZdlPv();

s32 ScriptArrayType_deletingDtor(s32 p0) {
    ScriptTypeHandler_dtorBase();
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 kScriptOperators[];

s32 ScriptOperator_GetInfo(s32 p0) {
    return ((s32)kScriptOperators + ((s32)p0 << 4));
}

#pragma thumb reset

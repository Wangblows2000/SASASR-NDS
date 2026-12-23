/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScriptTypeHandlers[];

s32 ScriptTypeHandler_FindForRef(s32 p0) {
    return *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p0 << 2));
}

#pragma thumb reset

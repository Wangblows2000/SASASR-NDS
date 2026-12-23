/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptType_GetName();

void ScriptVariant_GetTypeName(u8 *p0) {
    ScriptType_GetName(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset

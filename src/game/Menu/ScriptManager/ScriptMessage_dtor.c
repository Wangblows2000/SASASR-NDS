/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_dtor();

s32 ScriptMessage_dtor(s32 p0) {
    ScriptVariant_dtor(((u8 *)p0 + 0x10));
    return (s32)p0;
}

#pragma thumb reset

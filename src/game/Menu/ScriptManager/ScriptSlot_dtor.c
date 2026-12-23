/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_dtor();
s32 ScriptThread_dtorMember();

s32 ScriptSlot_dtor(s32 p0) {
    ScriptVariant_dtor(((u8 *)p0 + 0x40));
    ScriptThread_dtorMember(((u8 *)p0 + 0x8));
    return (s32)p0;
}

#pragma thumb reset

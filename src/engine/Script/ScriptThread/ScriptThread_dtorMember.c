/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_dtorBase();

s32 ScriptThread_dtorMember(s32 p0) {
    ScriptVm_dtorBase();
    return (s32)p0;
}

#pragma thumb reset

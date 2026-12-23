/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScriptSlots[];
void ScriptSlot_dtor();
s32 __cxa_vec_cleanup();

void ScriptManager_DestroySlots(void) {
    __cxa_vec_cleanup(sScriptSlots, 6, 0x48, (u32)ScriptSlot_dtor);
}

#pragma thumb reset

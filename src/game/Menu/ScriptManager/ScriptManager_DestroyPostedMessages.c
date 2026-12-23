/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPostedMessages[];
void ScriptMessage_dtor();
s32 __cxa_vec_cleanup();

void ScriptManager_DestroyPostedMessages(void) {
    __cxa_vec_cleanup(sPostedMessages, 0x10, 0x18, (u32)ScriptMessage_dtor);
}

#pragma thumb reset

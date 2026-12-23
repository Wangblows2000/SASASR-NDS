/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptHeap_FreeBuffer();

void ScriptManager_Shutdown(void) {
    ScriptHeap_FreeBuffer();
}

#pragma thumb reset

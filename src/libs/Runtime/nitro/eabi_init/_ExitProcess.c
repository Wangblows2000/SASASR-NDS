/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 sys_exit();

void _ExitProcess(void) {
    sys_exit();
}

#pragma thumb reset

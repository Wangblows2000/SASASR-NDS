#include <nitro/types.h>
#include "libs/Runtime/nitro/eabi_init.h"
#include "libs/Runtime/nitro/semihosted_console_io.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void _ExitProcess(void) {
    sys_exit();
}

#pragma thumb reset

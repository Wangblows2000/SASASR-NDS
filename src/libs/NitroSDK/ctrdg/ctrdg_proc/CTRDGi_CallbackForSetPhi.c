/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_ctrdg_proc[];

void CTRDGi_CallbackForSetPhi(void) {
    *(u32 *)((u8 *)sWork_ctrdg_proc + 0x4) = 0;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MB_CommGetChildUser();

void DWCi_MOV_ParentGetChildUser(void) {
    MB_CommGetChildUser(1);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_ParentAcceptChild();

void DWCUtilChildSender_AcceptChild(void) {
    DWCi_MOV_ParentAcceptChild();
}

#pragma thumb reset

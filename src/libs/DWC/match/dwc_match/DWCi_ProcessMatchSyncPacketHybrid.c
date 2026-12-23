/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_ProcessMatchSyncPacketMesh();

void DWCi_ProcessMatchSyncPacketHybrid(void) {
    DWCi_ProcessMatchSyncPacketMesh();
}

#pragma thumb reset

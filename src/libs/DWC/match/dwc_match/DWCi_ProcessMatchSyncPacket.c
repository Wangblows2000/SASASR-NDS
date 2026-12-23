/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_IsFullmeshTopology();
s32 DWCi_ProcessMatchSyncPacketHybrid();
s32 DWCi_ProcessMatchSyncPacketMesh();

void DWCi_ProcessMatchSyncPacket(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_IsFullmeshTopology();
    if (t0 != 0) {
        DWCi_ProcessMatchSyncPacketHybrid(p0, p1, p2);
        return;
    }
    DWCi_ProcessMatchSyncPacketMesh(p0, p1, p2);
}

#pragma thumb reset

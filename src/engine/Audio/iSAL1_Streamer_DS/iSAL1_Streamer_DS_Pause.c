#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x820c];
    u8 f820c[4];
    u32 f8210;
    u8 pad8214[0x821c - 0x8214];
    u32 f821c;
} UnkStruct_0205a788;

BOOL iSAL1_Streamer_Pause(UnkStruct_0205a788 *p);
u32 NNS_SndArcStrmGetCurrentPlayingPos(void *p);
void NNS_SndArcStrmStop(void *p, u32 a);

s32 iSAL1_Streamer_DS_Pause(UnkStruct_0205a788 *p) {
    if (iSAL1_Streamer_Pause(p)) {
        return 1;
    }
    p->f821c = NNS_SndArcStrmGetCurrentPlayingPos(p->f820c);
    NNS_SndArcStrmStop(p->f820c, 0);
    p->f8210 = 1;
    return 0;
}

#pragma thumb reset

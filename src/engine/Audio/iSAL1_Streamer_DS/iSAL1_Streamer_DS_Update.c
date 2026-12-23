#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x48];
    u32 f48;
} UnkStruct_0205a7f0_sub;

typedef struct {
    u8 pad0[0x34];
    UnkStruct_0205a7f0_sub *f34;
    u8 pad38[0x7c - 0x38];
    s32 f7c;
    u8 pad80[0x88 - 0x80];
    u8 f88;
    u8 pad89[0x820c - 0x89];
    u8 f820c[4];
    u32 f8210;
} UnkStruct_0205a7f0;

extern u8 data_02109df4[];

void iSAL1_Streamer_Update(UnkStruct_0205a7f0 *p);
void NNS_SndArcStrmGetTimeLength(void *p);
u32 NNS_SndArcStrmGetCurrentPlayingPos(void *p);
void NNS_SndArcStrmStart(void *p, u32 a, u32 b);
void Debug_Printf(void *p);

s32 iSAL1_Streamer_DS_Update(UnkStruct_0205a7f0 *p) {
    u32 r;
    iSAL1_Streamer_Update(p);
    if (p->f34 == NULL) {
        return 0;
    }
    if (p->f34->f48 == 0) {
        return 1;
    }
    NNS_SndArcStrmGetTimeLength(p->f820c);
    r = NNS_SndArcStrmGetCurrentPlayingPos(p->f820c);
    if (p->f7c == 4 && p->f8210 == 0 && r == 0) {
        if (p->f88) {
            NNS_SndArcStrmStart(p->f820c, 0, 0);
        } else {
            p->f7c = 2;
            Debug_Printf(data_02109df4);
        }
    }
    return 0;
}

#pragma thumb reset

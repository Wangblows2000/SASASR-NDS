#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u8 active;
    u8 pad2d[0x44 - 0x2d];
} UnkPlayer_020c6738;

extern UnkPlayer_020c6738 sSeqPlayer[];

void NNSi_SndPlayerStopSeq(UnkPlayer_020c6738 *p, u32 arg);

void NNS_SndPlayerStopSeqAll(u32 arg) {
    int i;
    for (i = 0; i < 16; i++) {
        if (sSeqPlayer[i].active) {
            NNSi_SndPlayerStopSeq(&sSeqPlayer[i], arg);
        }
    }
}

#pragma thumb reset

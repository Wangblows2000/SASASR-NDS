#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8c];
    u32 f8c[2];
    u8 pad94[0x148 - 0x94];
    u32 f148;
    u32 f14c;
    u8 f150;
    u8 f151;
    u8 f152;
    u8 pad153;
    u32 f154;
    u32 f158;
    u32 f15c;
    u32 f160;
    u8 pad164[0x8210 - 0x164];
    u32 f8210;
    u8 pad8214[0x821c - 0x8214];
    u32 f821c;
} UnkStruct_0205a61c;

void iSAL1_Streamer_Reset(UnkStruct_0205a61c *p);

void iSAL1_Streamer_DS_Reset(UnkStruct_0205a61c *p) {
    u32 i;
    iSAL1_Streamer_Reset(p);
    for (i = 0; i < 2; i++) {
        p->f8c[i] = 0;
    }
    p->f148 = 0;
    p->f14c = 0;
    p->f154 = 0;
    p->f151 = 0;
    p->f152 = 0;
    p->f150 = 0;
    p->f15c = 0;
    p->f158 = 0;
    p->f160 = 0;
    p->f8210 = 0;
    p->f821c = 0;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u8 pad2[0x42];
} UnkEnt_0208c220;

typedef struct {
    u8 pad0[0x100];
    UnkEnt_0208c220 ents[3];
    u8 pad1cc[0x200 - 0x1cc];
    u16 f200;
    u16 f202;
    u8 pad204[4];
    u32 f208[16];
    u8 pad248[0xa93 - 0x248];
    u8 fa93;
    u32 fa94;
} UnkWork_0208c220;

extern UnkWork_0208c220 *sWork_mov_parent;

void DWCi_MOV_ParentProcessReceivedData(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (sWork_mov_parent->f208[i] != 0) {
            UnkEnt_0208c220 *e = &sWork_mov_parent->ents[i];
            if (i == 1) {
                if (sWork_mov_parent->fa93 == 1) {
                    if (e->f0 != 0x10) {
                        return;
                    }
                    sWork_mov_parent->fa94++;
                    if (!(sWork_mov_parent->fa94 & 1)) {
                        sWork_mov_parent->f200++;
                        if (sWork_mov_parent->f200 >= 0x24) {
                            sWork_mov_parent->f200 = 0;
                        }
                    }
                } else {
                    sWork_mov_parent->f202 = 0xbc;
                    if (e->f0 == 0xbd) {
                        sWork_mov_parent->fa93 = 1;
                        sWork_mov_parent->f200 = 0;
                        sWork_mov_parent->fa94 = 0;
                    }
                }
            }
        }
    }
}

#pragma thumb reset

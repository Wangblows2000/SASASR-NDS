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

extern UnkWork_0208c220 *data_02120388;

void func_0208c220(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (data_02120388->f208[i] != 0) {
            UnkEnt_0208c220 *e = &data_02120388->ents[i];
            if (i == 1) {
                if (data_02120388->fa93 == 1) {
                    if (e->f0 != 0x10) {
                        return;
                    }
                    data_02120388->fa94++;
                    if (!(data_02120388->fa94 & 1)) {
                        data_02120388->f200++;
                        if (data_02120388->f200 >= 0x24) {
                            data_02120388->f200 = 0;
                        }
                    }
                } else {
                    data_02120388->f202 = 0xbc;
                    if (e->f0 == 0xbd) {
                        data_02120388->fa93 = 1;
                        data_02120388->f200 = 0;
                        data_02120388->fa94 = 0;
                    }
                }
            }
        }
    }
}

#pragma thumb reset

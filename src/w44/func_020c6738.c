#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u8 active;
    u8 pad2d[0x44 - 0x2d];
} UnkPlayer_020c6738;

extern UnkPlayer_020c6738 data_021263c8[];

void func_020c6a4c(UnkPlayer_020c6738 *p, u32 arg);

void func_020c6738(u32 arg) {
    int i;
    for (i = 0; i < 16; i++) {
        if (data_021263c8[i].active) {
            func_020c6a4c(&data_021263c8[i], arg);
        }
    }
}

#pragma thumb reset

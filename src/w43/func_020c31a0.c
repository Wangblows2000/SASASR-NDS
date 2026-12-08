#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020c31a0 {
    u16 w;
    u16 h;
    u16 unk4;
} UnkEnt_020c31a0;

const UnkEnt_020c31a0 *func_020c31a0(const UnkEnt_020c31a0 *tab, s32 w, s32 h) {
    int i;
    for (i = 0; i < 4; i++) {
        if (w <= tab[i].w && h <= tab[i].h) {
            return &tab[i];
        }
    }
    return &tab[3];
}

#pragma thumb reset

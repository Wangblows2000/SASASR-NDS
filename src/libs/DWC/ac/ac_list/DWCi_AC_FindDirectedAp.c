#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 val : 7;
    u8 flag : 1;
} UnkBits_0206fdcc;

u8 DWCi_AC_FindDirectedAp(u8 *o) {
    u8 i;
    u8 r = 0;
    for (i = 0; i < o[0xd12]; i++) {
        if (((UnkBits_0206fdcc *)(o + i * 4 + 0x447))->flag == 0) {
            r = i;
            break;
        }
    }
    return r;
}

#pragma thumb reset

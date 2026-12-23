#include <nitro/types.h>

#pragma thumb on

extern s8 data_0210d338[];

void DWCi_Acc_U64ToString32(u64 v, s32 bits, char *out) {
    s32 i;
    s32 n = (bits + 4) / 5;
    const s8 *tab = data_0210d338;
    for (i = 0; i < n; i++) {
        *(out + n - 1 - i) = tab[v & 0x1f];
        v >>= 5;
    }
    out[n] = 0;
}

#pragma thumb reset

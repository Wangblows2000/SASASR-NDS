#include <nitro/types.h>

extern u8 data_02102d5c[];

#pragma thumb on
int func_020e6ac0(const u8 *a, const u8 *b) {
    u8 ca, cb;
    int c;
    for (;;) {
        c = *a++;
        ca = (u8)((c < 0 || c >= 0x80) ? c : data_02102d5c[c]);
        c = *b++;
        cb = (u8)((c < 0 || c >= 0x80) ? c : data_02102d5c[c]);
        if (ca < cb) return -1;
        if (ca > cb) return 1;
        if (ca == 0) return 0;
    }
}
#pragma thumb reset

#include <nitro/types.h>

extern u8 __lower_mapC[];

#pragma thumb on
int __stricmp(const u8 *a, const u8 *b) {
    u8 ca, cb;
    int c;
    for (;;) {
        c = *a++;
        ca = (u8)((c < 0 || c >= 0x80) ? c : __lower_mapC[c]);
        c = *b++;
        cb = (u8)((c < 0 || c >= 0x80) ? c : __lower_mapC[c]);
        if (ca < cb) return -1;
        if (ca > cb) return 1;
        if (ca == 0) return 0;
    }
}
#pragma thumb reset

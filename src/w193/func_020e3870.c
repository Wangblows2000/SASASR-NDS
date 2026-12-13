#include <nitro/types.h>

#pragma thumb on

int func_020e3870(const char *a, const char *b) {
    const u8 *p = (const u8 *)a;
    const u8 *q = (const u8 *)b;
    u32 c;
    u32 v;
    int d;
    u32 k;
    u32 n;

    c = *p;
    if ((d = c - *q) != 0) {
        return d;
    }
    k = (u32)p & 3;
    if (((u32)q & 3) == k) {
        if (k) {
            if (!c) {
                return 0;
            }
            for (n = 3 - k; n; n--) {
                c = *++p;
                if ((d = c - *++q) != 0) {
                    return d;
                }
                if (!c) {
                    return 0;
                }
            }
            p++;
            q++;
        }
        c = *(const u32 *)p;
        v = *(const u32 *)q;
        if (!((c - 0x01010101) & ~c & (0x01010101 << 7))) {
            while (c == v) {
                p += 4;
                c = *(const u32 *)p;
                q += 4;
                v = *(const u32 *)q;
                if ((c - 0x01010101) & (0x01010101 << 7)) {
                    goto tail;
                }
            }
            p--;
            q--;
            goto bytes;
        }
tail:
        c = *p;
        if ((d = c - *q) != 0) {
            return d;
        }
    }
bytes:
    if (!c) {
        return 0;
    }
    do {
        c = *++p;
        if ((d = c - *++q) != 0) {
            return d;
        }
    } while (c);
    return 0;
}

#pragma thumb reset

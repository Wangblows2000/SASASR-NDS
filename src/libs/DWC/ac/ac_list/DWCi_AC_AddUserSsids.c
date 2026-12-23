#include <nitro/types.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

static inline BOOL copySlot(W23Slot *e, const u8 *src, u8 type) {
    u8 j;
    for (j = 0; j < 0x20; j++) {
        if (src[j] == 0) {
            break;
        }
        e->data[j] = src[j];
    }
    if (j != 0) {
        e->len = j;
        e->type = type;
        return TRUE;
    }
    return FALSE;
}

u8 DWCi_AC_AddUserSsids(u8 *o) {
    s32 k;
    u8 cnt;
    u8 *b;
    W23Slot *e;
    e = (W23Slot *)(o + 0x300);
    cnt = 0;
    b = o;
    for (k = 0; k < 3; k++) {
        u8 m = ((W23Nibbles *)(o + 0xd0c))->lo;
        if ((m == 0 || m == k + 1) && b[0xe7] != 0xff) {
            if (copySlot(e, b + 0x40, k)) {
                cnt++;
                e++;
            }
            if (b[0xe7] == 1) {
                if (copySlot(e, b + 0x60, k + 3)) {
                    cnt++;
                    e++;
                }
            }
        }
        b += 0x100;
    }
    return cnt;
}

#pragma thumb reset

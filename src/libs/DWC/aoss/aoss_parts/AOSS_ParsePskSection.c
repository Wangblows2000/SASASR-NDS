// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_ParsePskSection(u8 *src, AossPskInfo *out) {
    AossRecord *t = (AossRecord *)(src + 6);
    u32 n;
    for (;;) {
        n = AOSS_NToHs(t->length);
        switch (t->type) {
        case 0x30:
        case 0x40:
            if (n > 0x40) {
                return -1;
            }
            break;
        case 0x35:
        case 0x45:
            if (n > 0x21) {
                return -1;
            }
            break;
        }
        switch (t->type) {
        case 0x30:
        case 0x40:
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(((u8 *)&out->key), t->data, n);
            out->keyLength = n;
            break;
        case 0x35:
        case 0x45:
            if (n != 0 && t->data[n - 1] != 0) {
                return -1;
            }
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(((u8 *)&out->ssid), t->data, n);
            break;
        default:
            return -1;
        }
        if (t->next == 0) {
            break;
        }
        t = (AossRecord *)(src + 6 + AOSS_NToHs(t->next));
    }
    return 0;
}

#pragma thumb reset

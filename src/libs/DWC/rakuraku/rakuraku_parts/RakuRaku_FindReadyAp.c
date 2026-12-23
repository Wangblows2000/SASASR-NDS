// cc: 2.0/sp1p5
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/gsLargeInt.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

BOOL RakuRaku_FindReadyAp(gsLargeInt_t *a, gsLargeInt_t *b, u32 *out) {
    u8 *p;
    BOOL found = FALSE;
    BOOL ret = FALSE;
    BOOL f1;
    BOOL f2;
    u32 n;
    u32 i;
    RakuRakuScanEntry *ea = (RakuRakuScanEntry *)a->mData;
    RakuRakuScanEntry *eb = (RakuRakuScanEntry *)b->mData;
    u32 j;
    u32 len;

    for (i = found; i < a->mLength; i++) {
        char buf[0x22] = {0};
        memcpy(buf, ((u8 *)&ea->ssid), 0x20);
        buf[ea->ssidLength] = 0;
        n = b->mLength;
        j = 0;
        if (j < n) {
        p = (u8 *)ea;
        p += 0x28;
        len = ea->ssidLength;
        do {
            if (len == 0 || len > 0x20) {
                break;
            }
            if (len == 1 && (((u8 *)&ea->ssid)[0] == 0 || ((u8 *)&ea->ssid)[0] == 0x20)) {
                break;
            }
            if (memcmp(buf, ((u8 *)&eb->ssid), strlen(buf)) == 0 &&
                memcmp(p, eb->bssid, 6) == 0 &&
                ea->isEncrypted != eb->isEncrypted && ea->isEncrypted == 0) {
                found = TRUE;
                break;
            }
            j++;
            eb++;
        } while (j < n);
        }
        if (found) {
            break;
        }
        ea++;
        eb = (RakuRakuScanEntry *)b->mData;
    }
    if (!found) {
        char buf2[0x22] = {0};
        f1 = FALSE;
        f2 = FALSE;
        ea = (RakuRakuScanEntry *)a->mData;
        eb = (RakuRakuScanEntry *)b->mData;
        for (j = f1; j < b->mLength; j++, eb++) {
            memcpy(buf2, ((u8 *)&eb->ssid), 0x20);
            buf2[eb->ssidLength] = 0;
            if (memcmp(buf2, data_0210d580, strlen(data_0210d580)) == 0 && eb->isEncrypted == 0) {
                f2 = TRUE;
                break;
            }
        }
        for (i = 0; i < a->mLength; i++, ea++) {
            memcpy(buf2, ((u8 *)&ea->ssid), 0x20);
            buf2[ea->ssidLength] = 0;
            if (strlen(buf2) == strlen(data_0210d580) &&
                memcmp(buf2, data_0210d580, strlen(data_0210d580)) == 0 && ea->isEncrypted == 0) {
                f1 = TRUE;
                break;
            }
        }
        if (f1 && !f2) {
            found = TRUE;
        }
    }
    if (found) {
        *out = i;
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset

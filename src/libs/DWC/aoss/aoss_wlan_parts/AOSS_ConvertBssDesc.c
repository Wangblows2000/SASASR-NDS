// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void AOSS_ConvertBssDesc(WMBssDesc *s, AossApEntry *d) {
    s32 i;
    s32 n;
    d->ssidLength = s->ssidLength;
    MIi_CpuCopy16(s->ssid, d->ssid, 0x20);
    d->channel = s->channel;
    MIi_CpuCopy16(s->bssid, d->bssid, 6);
    n = 0;
    for (i = 0; i < 12; i++) {
        if (kAossRates[i].mask & s->rateSetSupport) {
            d->rates[n] = kAossRates[i].rate;
            if (kAossRates[i].mask & s->rateSetBasic) {
                d->rates[n] |= 0x80;
            }
            n++;
        }
    }
    d->rateCount = n;
    d->beaconPeriod = s->beaconPeriod;
    i = s->capaInfo & 3;
    if (i == 1) {
        d->bssType = 1;
    } else if (i == 2) {
        d->bssType = 2;
    } else {
        d->bssType = 0;
    }
}

#pragma thumb reset

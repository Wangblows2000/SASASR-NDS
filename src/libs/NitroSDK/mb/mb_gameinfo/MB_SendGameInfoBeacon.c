#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

BOOL MBi_SelectNextGameInfo(void);
void MBi_ReadyFixedBeacon(void);
void MBi_SendFixedBeacon(void *a, void *b, u32 c);
void MBi_ReadyVolatBeacon(void);
void MBi_SendVolatBeacon(void *a, void *b, u32 c);

void MB_SendGameInfoBeacon(void *a, void *b, u32 c) {
    for (;;) {
        switch (sSendStatus_mb_gameinfo.state) {
        case 0:
        case 1:
            if (!MBi_SelectNextGameInfo()) {
                return;
            }
            break;
        case 2:
            MBi_ReadyFixedBeacon();
            break;
        case 3:
            MBi_SendFixedBeacon(a, b, c);
            return;
        case 4:
            MBi_ReadyVolatBeacon();
            break;
        case 5:
            MBi_SendVolatBeacon(a, b, c);
            return;
        case 6:
            break;
        }
    }
}

#pragma thumb reset

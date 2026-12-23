// bss: 0x02128e60-0x02128e64
#include <nitro/types.h>
#include "libs/NitroSDK/card/card_event.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

CARDEventHook *sEventHooks_card_event = 0;

void CARDi_NotifyEvent(u32 a, u32 b) {
    u32 en = OS_DisableInterrupts();
    CARDEventHook *p;
    CARDEventHook *n;
    n = sEventHooks_card_event;
    p = (CARDEventHook *)&sEventHooks_card_event;
    while (n != 0) {
        if (n->callback != 0) {
            n->callback(n->arg, a, b);
        }
        if (p->next == n) {
            p = p->next;
        }
        n = p->next;
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset

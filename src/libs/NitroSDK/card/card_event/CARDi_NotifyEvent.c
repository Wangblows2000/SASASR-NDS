// bss: 0x02128e60-0x02128e64
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_02128e60 {
    struct UnkNode_02128e60 *next;
    void *arg;
    void (*cb)(void *arg, u32 a, u32 b);
} UnkNode_02128e60;

UnkNode_02128e60 *sEventHooks_card_event = 0;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);

void CARDi_NotifyEvent(u32 a, u32 b) {
    u32 en = OS_DisableInterrupts();
    UnkNode_02128e60 *p;
    UnkNode_02128e60 *n;
    n = sEventHooks_card_event;
    p = (UnkNode_02128e60 *)&sEventHooks_card_event;
    while (n != 0) {
        if (n->cb != 0) {
            n->cb(n->arg, a, b);
        }
        if (p->next == n) {
            p = p->next;
        }
        n = p->next;
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset

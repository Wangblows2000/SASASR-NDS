#include <nitro/types.h>

typedef struct {
    u32 busy;
    u32 irq;
} UnkLock_020e0074;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u32 OS_ReadOwnerOfLockWord(void *p);
s32 OS_TryLockCartridge(u16 id);
void WaitByLoop(s32 n);

#pragma thumb on
void CTRDGi_LockByProcessor(u16 id, UnkLock_020e0074 *l) {
    for (;;) {
        l->irq = OS_DisableInterrupts();
        if ((l->busy = OS_ReadOwnerOfLockWord((void *)0x02ffffe8) & 0x40) != 0) {
            break;
        }
        if (OS_TryLockCartridge(id) == 0) {
            break;
        }
        OS_RestoreInterrupts(l->irq);
        WaitByLoop(1);
    }
}
#pragma thumb reset

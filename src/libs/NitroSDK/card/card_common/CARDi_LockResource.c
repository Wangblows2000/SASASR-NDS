// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_Terminate(void);
void OS_SleepThread(void *q);

void CARDi_LockResource(s32 id, s32 mode) {
    UnkCard_02128940 *c = &cardi_common;
    u32 en = OS_DisableInterrupts();
    if (c->lockId == id) {
        if (c->lockMode != mode) {
            OS_Terminate();
        }
    } else {
        while (c->lockId != -3) {
            OS_SleepThread(c->queue);
        }
        c->lockId = id;
        c->lockMode = mode;
    }
    c->lockCount++;
    OS_RestoreInterrupts(en);
}

#pragma thumb reset

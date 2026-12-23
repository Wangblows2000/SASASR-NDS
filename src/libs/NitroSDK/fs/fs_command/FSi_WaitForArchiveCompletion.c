#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *q);

s32 FSi_WaitForArchiveCompletion(UnkCmd_020ca658 *o, s32 res) {
    if (res == 0x100) {
        u32 en = OS_DisableInterrupts();
        while (!(o->flags & 8)) {
            OS_SleepThread(o->queue);
        }
        OS_RestoreInterrupts(en);
        o->flags &= ~8;
        res = o->result;
    }
    return res;
}

#pragma thumb reset

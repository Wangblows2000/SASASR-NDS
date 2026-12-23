#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_WakeupThread(void *q);
s32 FSi_InvokeCommand(UnkCmd_020ca658 *p, u32 cmd);
UnkCmd_020ca658 *FSi_NextCommand(void *arc, BOOL f);

void FSi_ExecuteAsyncCommand(UnkCmd_020ca658 *p) {
    void *arc = p->owner;
    while (p != 0) {
        u32 en = OS_DisableInterrupts();
        p->flags |= 0x40;
        if (p->flags & 4) {
            OS_WakeupThread(p->queue);
            p = 0;
        }
        OS_RestoreInterrupts(en);
        if (p == 0) {
            break;
        }
        if (FSi_InvokeCommand(p, (u8)(p->flags >> 8)) == 0x100) {
            break;
        }
        p = FSi_NextCommand(arc, TRUE);
    }
}

#pragma thumb reset

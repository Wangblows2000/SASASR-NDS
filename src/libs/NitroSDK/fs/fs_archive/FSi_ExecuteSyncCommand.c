#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *q);
s32 FSi_InvokeCommand(UnkCmd_020ca658 *p, u32 cmd);
UnkCmd_020ca658 *FSi_NextCommand(void *arc, BOOL f);
void FSi_ReleaseCommand(UnkCmd_020ca658 *o, s32 res);
void FSi_ExecuteAsyncCommand(UnkCmd_020ca658 *p);

void FSi_ExecuteSyncCommand(UnkCmd_020ca658 *p) {
    u32 en = OS_DisableInterrupts();
    while (!(p->flags & 0x40) && (p->flags & 1)) {
        OS_SleepThread(p->queue);
    }
    OS_RestoreInterrupts(en);
    if (p->flags & 0x40) {
        void *arc = p->owner;
        UnkCmd_020ca658 *next;
        FSi_ReleaseCommand(p, FSi_InvokeCommand(p, (u8)(*(volatile u32 *)&p->flags >> 8)));
        next = FSi_NextCommand(arc, TRUE);
        if (next != 0) {
            FSi_ExecuteAsyncCommand(next);
        }
    }
}

#pragma thumb reset

#include <nitro/types.h>
#include <w46/fs.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_WakeupThread(void *q);
void FSi_ReleaseCommand(UnkCmd_020ca658 *o, s32 res);
UnkCmd_020ca658 *FSi_NextCommand(UnkArc_020cabbc *arc, BOOL f);
void FSi_ExecuteAsyncCommand(UnkCmd_020ca658 *p);

void FS_NotifyArchiveAsyncEnd(UnkArc_020cabbc *arc, s32 res) {
    UnkCmd_020ca658 *p = arc->cmds;
    if (p->flags & 4) {
        u32 en = OS_DisableInterrupts();
        p->flags |= 8;
        p->result = res;
        OS_WakeupThread(p->queue);
        OS_RestoreInterrupts(en);
    } else {
        FSi_ReleaseCommand(p, res);
        p = FSi_NextCommand(arc, TRUE);
        if (p != 0) {
            FSi_ExecuteAsyncCommand(p);
        }
    }
}

#pragma thumb reset

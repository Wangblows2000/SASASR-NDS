#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_WakeupThread(void *q);
BOOL FSi_IsEventCommand(u32 cmd);

void FSi_ReleaseCommand(UnkCmd_020ca658 *o, s32 res) {
    u32 en = OS_DisableInterrupts();
    UnkCmdOwner_020ca658 *owner = (UnkCmdOwner_020ca658 *)o->owner;
    u32 cmd;
    if (owner != 0) {
        UnkCmd_020ca658 *n = owner->head;
        UnkCmd_020ca658 **pp = &owner->head;
        while (n != 0) {
            if (n == o) {
                *pp = o->next;
                break;
            }
            pp = &n->next;
            n = n->next;
        }
        o->next = 0;
    }
    cmd = (u8)(o->flags >> 8);
    if (!FSi_IsEventCommand(cmd) && owner != 0) {
        owner->lastCmd = cmd;
        owner->lastRes = res;
    }
    o->result = res;
    o->flags &= ~0xcf;
    OS_WakeupThread(o->queue);
    OS_RestoreInterrupts(en);
}

#pragma thumb reset

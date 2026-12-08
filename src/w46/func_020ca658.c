#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d60(void *q);
BOOL func_020ca638(u32 cmd);

void func_020ca658(UnkCmd_020ca658 *o, s32 res) {
    u32 en = func_020d83fc();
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
    if (!func_020ca638(cmd) && owner != 0) {
        owner->lastCmd = cmd;
        owner->lastRes = res;
    }
    o->result = res;
    o->flags &= ~0xcf;
    func_020d6d60(o->queue);
    func_020d8410(en);
}

#pragma thumb reset

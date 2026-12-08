#include <nitro/types.h>
#include <w46/fs.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d60(void *q);
void func_020ca658(UnkCmd_020ca658 *o, s32 res);
UnkCmd_020ca658 *func_020ca91c(UnkArc_020cabbc *arc, BOOL f);
void func_020caa30(UnkCmd_020ca658 *p);

void func_020cb118(UnkArc_020cabbc *arc, s32 res) {
    UnkCmd_020ca658 *p = arc->cmds;
    if (p->flags & 4) {
        u32 en = func_020d83fc();
        p->flags |= 8;
        p->result = res;
        func_020d6d60(p->queue);
        func_020d8410(en);
    } else {
        func_020ca658(p, res);
        p = func_020ca91c(arc, TRUE);
        if (p != 0) {
            func_020caa30(p);
        }
    }
}

#pragma thumb reset

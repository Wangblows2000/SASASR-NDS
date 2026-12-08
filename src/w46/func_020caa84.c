#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *q);
s32 func_020ca700(UnkCmd_020ca658 *p, u32 cmd);
UnkCmd_020ca658 *func_020ca91c(void *arc, BOOL f);
void func_020ca658(UnkCmd_020ca658 *o, s32 res);
void func_020caa30(UnkCmd_020ca658 *p);

void func_020caa84(UnkCmd_020ca658 *p) {
    u32 en = func_020d83fc();
    while (!(p->flags & 0x40) && (p->flags & 1)) {
        func_020d6d2c(p->queue);
    }
    func_020d8410(en);
    if (p->flags & 0x40) {
        void *arc = p->owner;
        UnkCmd_020ca658 *next;
        func_020ca658(p, func_020ca700(p, (u8)(*(volatile u32 *)&p->flags >> 8)));
        next = func_020ca91c(arc, TRUE);
        if (next != 0) {
            func_020caa30(next);
        }
    }
}

#pragma thumb reset

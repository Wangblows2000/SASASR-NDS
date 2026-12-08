#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d60(void *q);
s32 func_020ca700(UnkCmd_020ca658 *p, u32 cmd);
UnkCmd_020ca658 *func_020ca91c(void *arc, BOOL f);

void func_020caa30(UnkCmd_020ca658 *p) {
    void *arc = p->owner;
    while (p != 0) {
        u32 en = func_020d83fc();
        p->flags |= 0x40;
        if (p->flags & 4) {
            func_020d6d60(p->queue);
            p = 0;
        }
        func_020d8410(en);
        if (p == 0) {
            break;
        }
        if (func_020ca700(p, (u8)(p->flags >> 8)) == 0x100) {
            break;
        }
        p = func_020ca91c(arc, TRUE);
    }
}

#pragma thumb reset

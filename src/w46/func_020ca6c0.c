#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *q);

s32 func_020ca6c0(UnkCmd_020ca658 *o, s32 res) {
    if (res == 0x100) {
        u32 en = func_020d83fc();
        while (!(o->flags & 8)) {
            func_020d6d2c(o->queue);
        }
        func_020d8410(en);
        o->flags &= ~8;
        res = o->result;
    }
    return res;
}

#pragma thumb reset

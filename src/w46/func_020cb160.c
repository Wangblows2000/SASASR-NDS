#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *q);
void func_020caa84(UnkCmd_020ca658 *p);

static inline BOOL isBusy_020cb160(UnkCmd_020ca658 *p) {
    BOOL r;
    if (p->flags & 1) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL func_020cb160(UnkCmd_020ca658 *p) {
    BOOL r = FALSE;
    u32 en = func_020d83fc();
    if (isBusy_020cb160(p) != FALSE) {
        if (!(*(volatile u32 *)&p->flags & 0x44)) {
            r = TRUE;
        } else {
            r = FALSE;
        }
        if (r) {
            p->flags |= 4;
        }
    }
    func_020d8410(en);
    if (r) {
        func_020caa84(p);
    } else {
        en = func_020d83fc();
        while (p->flags & 1) {
            func_020d6d2c(p->queue);
        }
        func_020d8410(en);
    }
    return p->result == 0;
}

#pragma thumb reset

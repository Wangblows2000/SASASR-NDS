#include <nitro/types.h>
#include <w46/fs.h>
#include <w46/cmd.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
UnkCmd_020ca658 *func_020ca91c(UnkArc_020cabbc *arc, BOOL f);
void func_020caa30(UnkCmd_020ca658 *p);

static inline BOOL isSuspended_020cb0d4(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 8) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL func_020cb0d4(UnkArc_020cabbc *arc) {
    u32 en = func_020d83fc();
    UnkCmd_020ca658 *p;
    BOOL r;
    if (isSuspended_020cb0d4(arc) != FALSE) {
        r = FALSE;
    } else {
        r = TRUE;
    }
    if (!r) {
        arc->flags &= ~8;
    }
    func_020d8410(en);
    p = func_020ca91c(arc, TRUE);
    if (p != 0) {
        func_020caa30(p);
    }
    return r;
}

#pragma thumb reset

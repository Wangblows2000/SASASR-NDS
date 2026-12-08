#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *q);

static inline BOOL isSuspended_020cb064(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 8) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL func_020cb064(UnkArc_020cabbc *arc) {
    u32 en = func_020d83fc();
    BOOL r;
    if (isSuspended_020cb064(arc) != FALSE) {
        r = FALSE;
    } else {
        r = TRUE;
    }
    if (r) {
        u32 f = *(volatile u32 *)&arc->flags;
        if (!(f & 0x10)) {
            arc->flags = f | 8;
        } else {
            u32 en2;
            arc->flags = f | 0x40;
            en2 = func_020d83fc();
            while (arc->flags & 0x40) {
                func_020d6d2c((u8 *)arc + 0xc);
            }
            func_020d8410(en2);
        }
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset

#include <nitro/types.h>
#include <w71/fs.h>

#pragma thumb on

void func_020d86f4(void);
u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020ca658(W71File *f, u32 res);
W71File *func_020ca91c(W71Arc *a, BOOL start);
void func_020caa84(W71File *f);
void func_020caa30(W71File *f);

static inline BOOL IsBusy(volatile W71File *f) {
    return (f->flags & 1) ? TRUE : FALSE;
}

BOOL func_020caae4(W71File *f, u32 cmd, BOOL sync) {
    u32 en;
    BOOL start;
    W71Arc *a;
    BOOL ret = FALSE;
    W71File *p;

    a = f->arc;
    if (IsBusy(f)) {
        func_020d86f4();
    }
    if (!a) {
        f->result = 6;
        return FALSE;
    }
    f->result = 2;
    {
        u32 *pf = &f->flags;
        *pf = (*pf & 0xffff00ff) | (cmd << 8) | 1;
    }
    f->next = NULL;
    if (sync) {
        f->flags |= 4;
    }
    en = func_020d83fc();
    if (a->flags & 0x80) {
        func_020ca658(f, 3);
    } else {
        W71File **pp = &a->list;
        while (*pp) {
            pp = &(*pp)->next;
        }
        *pp = f;
    }
    start = FALSE;
    if (a->list == f && !(a->flags & 0x10)) {
        start = TRUE;
    }
    func_020d8410(en);
    if (f->result != 3) {
        p = func_020ca91c(a, start);
        if (sync) {
            func_020caa84(f);
            ret = (f->result == 0) ? TRUE : FALSE;
        } else {
            if (p) {
                func_020caa30(p);
            }
            ret = TRUE;
        }
    }
    return ret;
}

#pragma thumb reset

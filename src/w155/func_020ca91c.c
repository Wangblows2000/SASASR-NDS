#include <nitro/types.h>

#pragma thumb on

typedef struct UnkFile_020ca91c {
    struct UnkFile_020ca91c *next; /* 0x00 */
    u32 f4;
    void *arc;                     /* 0x08 */
    u32 flags;                     /* 0x0c */
    u32 f10;
    u32 f14;
    u8 queue[8];                   /* 0x18 */
    u8 pad20[0x48 - 0x20];
} UnkFile_020ca91c;

typedef struct UnkArc_020ca91c {
    u32 f0;
    u32 f4;
    UnkFile_020ca91c *list; /* 0x08 */
    u8 queue[8];            /* 0x0c */
    u32 flags;              /* 0x14 */
} UnkArc_020ca91c;

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020ca658(UnkFile_020ca91c *f, u32 res);
void func_020ca700(UnkFile_020ca91c *f, u32 cmd);
void func_020cb280(UnkFile_020ca91c *f);
void func_020d6d60(void *q);

static inline BOOL IsBusy(volatile UnkFile_020ca91c *f) {
    BOOL r;
    if (f->flags & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

UnkFile_020ca91c *func_020ca91c(UnkArc_020ca91c *a, BOOL wait) {
    UnkFile_020ca91c tmp;
    u32 en;
    u32 en2;
    u32 en3;
    UnkFile_020ca91c *ret = NULL;
    BOOL s;

    en = func_020d83fc();
    if (a->flags & 0x20) {
        UnkFile_020ca91c *p, *next;
        p = a->list;
        a->flags &= ~0x20;
        for (; p; p = next) {
            next = p->next;
            if (IsBusy(p)) {
                func_020ca658(p, 3);
                if (!next) {
                    next = a->list;
                }
            }
        }
    }
    func_020d8410(en);
    en2 = func_020d83fc();
    if (!(a->flags & 0x40) && !(a->flags & 8) && a->list) {
        s = (wait && !(a->flags & 0x10)) ? TRUE : FALSE;
        if (s) {
            a->flags |= 0x10;
        }
        func_020d8410(en2);
        if (s) {
            func_020ca700(a->list, 9);
        }
        en3 = func_020d83fc();
        if (wait || s) {
            ret = a->list;
            ret->flags |= 0x40;
        }
        if (wait && (ret->flags & 4)) {
            func_020d6d60(ret->queue);
            ret = NULL;
        }
        func_020d8410(en3);
    } else {
        if (wait) {
            if (a->flags & 0x10) {
                func_020cb280(&tmp);
                tmp.arc = a;
                a->flags &= ~0x10;
                func_020ca700(&tmp, 10);
            }
            if (a->flags & 0x40) {
                a->flags = (a->flags & ~0x40) | 8;
                func_020d6d60(a->queue);
            }
        }
        func_020d8410(en2);
    }
    return ret;
}

#pragma thumb reset

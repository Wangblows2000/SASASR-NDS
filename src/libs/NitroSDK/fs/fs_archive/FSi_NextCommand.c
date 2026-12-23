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

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void FSi_ReleaseCommand(UnkFile_020ca91c *f, u32 res);
void FSi_InvokeCommand(UnkFile_020ca91c *f, u32 cmd);
void FS_InitFile(UnkFile_020ca91c *f);
void OS_WakeupThread(void *q);

static inline BOOL IsBusy(volatile UnkFile_020ca91c *f) {
    BOOL r;
    if (f->flags & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

UnkFile_020ca91c *FSi_NextCommand(UnkArc_020ca91c *a, BOOL wait) {
    UnkFile_020ca91c tmp;
    u32 en;
    u32 en2;
    u32 en3;
    UnkFile_020ca91c *ret = NULL;
    BOOL s;

    en = OS_DisableInterrupts();
    if (a->flags & 0x20) {
        UnkFile_020ca91c *p, *next;
        p = a->list;
        a->flags &= ~0x20;
        for (; p; p = next) {
            next = p->next;
            if (IsBusy(p)) {
                FSi_ReleaseCommand(p, 3);
                if (!next) {
                    next = a->list;
                }
            }
        }
    }
    OS_RestoreInterrupts(en);
    en2 = OS_DisableInterrupts();
    if (!(a->flags & 0x40) && !(a->flags & 8) && a->list) {
        s = (wait && !(a->flags & 0x10)) ? TRUE : FALSE;
        if (s) {
            a->flags |= 0x10;
        }
        OS_RestoreInterrupts(en2);
        if (s) {
            FSi_InvokeCommand(a->list, 9);
        }
        en3 = OS_DisableInterrupts();
        if (wait || s) {
            ret = a->list;
            ret->flags |= 0x40;
        }
        if (wait && (ret->flags & 4)) {
            OS_WakeupThread(ret->queue);
            ret = NULL;
        }
        OS_RestoreInterrupts(en3);
    } else {
        if (wait) {
            if (a->flags & 0x10) {
                FS_InitFile(&tmp);
                tmp.arc = a;
                a->flags &= ~0x10;
                FSi_InvokeCommand(&tmp, 10);
            }
            if (a->flags & 0x40) {
                a->flags = (a->flags & ~0x40) | 8;
                OS_WakeupThread(a->queue);
            }
        }
        OS_RestoreInterrupts(en2);
    }
    return ret;
}

#pragma thumb reset

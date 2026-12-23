#include <nitro/types.h>
#include <w71/fs.h>

#pragma thumb on

void OS_Terminate(void);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void FSi_ReleaseCommand(W71File *f, u32 res);
W71File *FSi_NextCommand(W71Arc *a, BOOL start);
void FSi_ExecuteSyncCommand(W71File *f);
void FSi_ExecuteAsyncCommand(W71File *f);

static inline BOOL IsBusy(volatile W71File *f) {
    return (f->flags & 1) ? TRUE : FALSE;
}

BOOL FSi_SendCommand(W71File *f, u32 cmd, BOOL sync) {
    u32 en;
    BOOL start;
    W71Arc *a;
    BOOL ret = FALSE;
    W71File *p;

    a = f->arc;
    if (IsBusy(f)) {
        OS_Terminate();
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
    en = OS_DisableInterrupts();
    if (a->flags & 0x80) {
        FSi_ReleaseCommand(f, 3);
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
    OS_RestoreInterrupts(en);
    if (f->result != 3) {
        p = FSi_NextCommand(a, start);
        if (sync) {
            FSi_ExecuteSyncCommand(f);
            ret = (f->result == 0) ? TRUE : FALSE;
        } else {
            if (p) {
                FSi_ExecuteAsyncCommand(p);
            }
            ret = TRUE;
        }
    }
    return ret;
}

#pragma thumb reset

#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *q);

static inline BOOL isSuspended_020cb064(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 8) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_SuspendArchive(UnkArc_020cabbc *arc) {
    u32 en = OS_DisableInterrupts();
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
            en2 = OS_DisableInterrupts();
            while (arc->flags & 0x40) {
                OS_SleepThread((u8 *)arc + 0xc);
            }
            OS_RestoreInterrupts(en2);
        }
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

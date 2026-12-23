#include <nitro/types.h>
#include <w46/fs.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
UnkCmd_020ca658 *FSi_NextCommand(UnkArc_020cabbc *arc, BOOL f);
void FSi_ExecuteAsyncCommand(UnkCmd_020ca658 *p);

static inline BOOL isSuspended_020cb0d4(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 8) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_ResumeArchive(UnkArc_020cabbc *arc) {
    u32 en = OS_DisableInterrupts();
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
    OS_RestoreInterrupts(en);
    p = FSi_NextCommand(arc, TRUE);
    if (p != 0) {
        FSi_ExecuteAsyncCommand(p);
    }
    return r;
}

#pragma thumb reset

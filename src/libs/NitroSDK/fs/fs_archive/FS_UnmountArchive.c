#include <nitro/types.h>
#include <w46/fs.h>
#include <w46/cmd.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    UnkArc_020cabbc *arc; /* 0x08 */
    u8 pad0c[0x48 - 0x0c];
} UnkFile_020cafec;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
BOOL FS_SuspendArchive(UnkArc_020cabbc *arc);
void FS_ResumeArchive(UnkArc_020cabbc *arc);
void FSi_ReleaseCommand(UnkCmd_020ca658 *o, s32 res);
void FS_InitFile(UnkFile_020cafec *f);
s32 FSi_InvokeCommand(UnkFile_020cafec *f, u32 cmd);

static inline BOOL isLoaded_020cafec(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_UnmountArchive(UnkArc_020cabbc *arc) {
    u32 en = OS_DisableInterrupts();
    if (isLoaded_020cafec(arc) != FALSE) {
        UnkFile_020cafec f;
        BOOL susp = FS_SuspendArchive(arc);
        UnkCmd_020ca658 *p;
        p = arc->cmds;
        arc->flags |= 0x80;
        while (p != 0) {
            UnkCmd_020ca658 *next = p->next;
            FSi_ReleaseCommand(p, 3);
            p = next;
        }
        arc->cmds = 0;
        if (susp) {
            FS_ResumeArchive(arc);
        }
        FS_InitFile(&f);
        f.arc = arc;
        FSi_InvokeCommand(&f, 0x12);
        arc->flags &= ~0xa2;
    }
    OS_RestoreInterrupts(en);
    return TRUE;
}

#pragma thumb reset

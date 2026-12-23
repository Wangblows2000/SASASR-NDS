#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_command.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

s32 FS_GetArchiveName(s32 p0) {
    s32 v0 = (s32)p0;
    if (*(s8 *)((u8 *)p0 + 3) != 0) {
        v0 = *(u32 *)v0;
    }
    return v0;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

#pragma thumb on

BOOL FS_MountArchive(FSArchive *arc, u32 base, u32 *table) {
    FSFile f;
    *(u32 *)((u8 *)arc + 0x20) = base;
    arc->vtbl = (const FSArchiveInterface *)table;
    FS_InitFile((UnkStruct_020cb280 *)&f);
    f.arc = arc;
    FSi_InvokeCommand(&f, 0x11);
    arc->flag |= 2;
    return TRUE;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

/* queued command object (0x020ca658 area) */

#pragma thumb on

static inline BOOL isLoaded_020cafec(FSArchive *arc) {
    BOOL r;
    if (arc->flag & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_UnmountArchive(FSArchive *arc) {
    u32 en = OS_DisableInterrupts();
    if (isLoaded_020cafec(arc) != FALSE) {
        FSFile f;
        BOOL susp = FS_SuspendArchive(arc);
        FSFile *p;
        p = arc->list;
        arc->flag |= 0x80;
        while (p != 0) {
            FSFile *next = p->next;
            FSi_ReleaseCommand((UnkCmd_020ca658 *)p, 3);
            p = next;
        }
        arc->list = 0;
        if (susp) {
            FS_ResumeArchive(arc);
        }
        FS_InitFile((UnkStruct_020cb280 *)&f);
        f.arc = arc;
        FSi_InvokeCommand(&f, 0x12);
        arc->flag &= ~0xa2;
    }
    OS_RestoreInterrupts(en);
    return TRUE;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

#pragma thumb on

static inline BOOL isSuspended_020cb064(FSArchive *arc) {
    BOOL r;
    if (arc->flag & 8) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_SuspendArchive(FSArchive *arc) {
    u32 en = OS_DisableInterrupts();
    BOOL r;
    if (isSuspended_020cb064(arc) != FALSE) {
        r = FALSE;
    } else {
        r = TRUE;
    }
    if (r) {
        u32 f = *(volatile u32 *)&arc->flag;
        if (!(f & 0x10)) {
            arc->flag = f | 8;
        } else {
            u32 en2;
            arc->flag = f | 0x40;
            en2 = OS_DisableInterrupts();
            while (arc->flag & 0x40) {
                ((void (*)(void *))OS_SleepThread)((u8 *)arc + 0xc);
            }
            OS_RestoreInterrupts(en2);
        }
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

/* queued command object (0x020ca658 area) */

#pragma thumb on

static inline BOOL isSuspended_020cb0d4(FSArchive *arc) {
    BOOL r;
    if (arc->flag & 8) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_ResumeArchive(FSArchive *arc) {
    u32 en = OS_DisableInterrupts();
    FSFile *p;
    BOOL r;
    if (isSuspended_020cb0d4(arc) != FALSE) {
        r = FALSE;
    } else {
        r = TRUE;
    }
    if (!r) {
        arc->flag &= ~8;
    }
    OS_RestoreInterrupts(en);
    p = FSi_NextCommand(arc, TRUE);
    if (p != 0) {
        FSi_ExecuteAsyncCommand(p);
    }
    return r;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

/* queued command object (0x020ca658 area) */

#pragma thumb on

void FS_NotifyArchiveAsyncEnd(FSArchive *arc, s32 res) {
    FSFile *p = arc->list;
    if (p->stat & 4) {
        u32 en = OS_DisableInterrupts();
        p->stat |= 8;
        p->error = res;
        OS_WakeupThread((OSThreadQueue *)((u8 *)&p->queue));
        OS_RestoreInterrupts(en);
    } else {
        FSi_ReleaseCommand((UnkCmd_020ca658 *)p, res);
        p = FSi_NextCommand(arc, TRUE);
        if (p != 0) {
            FSi_ExecuteAsyncCommand(p);
        }
    }
}

#pragma thumb reset


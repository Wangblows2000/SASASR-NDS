#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_command.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct UnkArg_020cac10 UnkArg_020cac10;

struct UnkArg_020cac10 {
    u32 id;
    char *path;
    u32 result;
    u32 flag;
};

#pragma thumb on

static inline BOOL IsBusy(volatile FSFile *f) {
    BOOL r;
    if (f->stat & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

FSFile *FSi_NextCommand(FSArchive *a, BOOL wait) {
    FSFile tmp;
    u32 en;
    u32 en2;
    u32 en3;
    FSFile *ret = NULL;
    BOOL s;

    en = OS_DisableInterrupts();
    if (a->flag & 0x20) {
        FSFile *p, *next;
        p = a->list;
        a->flag &= ~0x20;
        for (; p; p = next) {
            next = p->next;
            if (IsBusy(p)) {
                FSi_ReleaseCommand((UnkCmd_020ca658 *)p, 3);
                if (!next) {
                    next = a->list;
                }
            }
        }
    }
    OS_RestoreInterrupts(en);
    en2 = OS_DisableInterrupts();
    if (!(a->flag & 0x40) && !(a->flag & 8) && a->list) {
        s = (wait && !(a->flag & 0x10)) ? TRUE : FALSE;
        if (s) {
            a->flag |= 0x10;
        }
        OS_RestoreInterrupts(en2);
        if (s) {
            FSi_InvokeCommand(a->list, 9);
        }
        en3 = OS_DisableInterrupts();
        if (wait || s) {
            ret = a->list;
            ret->stat |= 0x40;
        }
        if (wait && (ret->stat & 4)) {
            OS_WakeupThread((OSThreadQueue *)((u8 *)&ret->queue));
            ret = NULL;
        }
        OS_RestoreInterrupts(en3);
    } else {
        if (wait) {
            if (a->flag & 0x10) {
                FS_InitFile((UnkStruct_020cb280 *)&tmp);
                tmp.arc = a;
                a->flag &= ~0x10;
                FSi_InvokeCommand(&tmp, 10);
            }
            if (a->flag & 0x40) {
                a->flag = (a->flag & ~0x40) | 8;
                OS_WakeupThread((OSThreadQueue *)((u8 *)&a->queue));
            }
        }
        OS_RestoreInterrupts(en2);
    }
    return ret;
}

#pragma thumb reset

/* queued command object (0x020ca658 area) */

#pragma thumb on

void FSi_ExecuteAsyncCommand(FSFile *p) {
    void *arc = p->arc;
    while (p != 0) {
        u32 en = OS_DisableInterrupts();
        p->stat |= 0x40;
        if (p->stat & 4) {
            OS_WakeupThread((OSThreadQueue *)((u8 *)&p->queue));
            p = 0;
        }
        OS_RestoreInterrupts(en);
        if (p == 0) {
            break;
        }
        if (FSi_InvokeCommand(p, (u8)(p->stat >> 8)) == 0x100) {
            break;
        }
        p = FSi_NextCommand(arc, TRUE);
    }
}

#pragma thumb reset

/* queued command object (0x020ca658 area) */

#pragma thumb on

void FSi_ExecuteSyncCommand(FSFile *p) {
    u32 en = OS_DisableInterrupts();
    while (!(p->stat & 0x40) && (p->stat & 1)) {
        OS_SleepThread((s32)((u8 *)&p->queue));
    }
    OS_RestoreInterrupts(en);
    if (p->stat & 0x40) {
        void *arc = p->arc;
        FSFile *next;
        FSi_ReleaseCommand((UnkCmd_020ca658 *)p, FSi_InvokeCommand(p, (u8)(*(volatile u32 *)&p->stat >> 8)));
        next = FSi_NextCommand(arc, TRUE);
        if (next != 0) {
            FSi_ExecuteAsyncCommand(next);
        }
    }
}

#pragma thumb reset

/* file/command object queued on an archive (size 0x48) */

#pragma thumb on

static inline BOOL IsBusy_FSi_SendCommand(volatile FSFile *f) {
    return (f->stat & 1) ? TRUE : FALSE;
}

BOOL FSi_SendCommand(FSFile *f, u32 cmd, BOOL sync) {
    u32 en;
    BOOL start;
    FSArchive *a;
    BOOL ret = FALSE;
    FSFile *p;

    a = f->arc;
    if (IsBusy_FSi_SendCommand(f)) {
        OS_Terminate();
    }
    if (!a) {
        f->error = 6;
        return FALSE;
    }
    f->error = 2;
    {
        u32 *pf = &f->stat;
        *pf = (*pf & 0xffff00ff) | (cmd << 8) | 1;
    }
    f->next = NULL;
    if (sync) {
        f->stat |= 4;
    }
    en = OS_DisableInterrupts();
    if (a->flag & 0x80) {
        FSi_ReleaseCommand((UnkCmd_020ca658 *)f, 3);
    } else {
        FSFile **pp = &a->list;
        while (*pp) {
            pp = &(*pp)->next;
        }
        *pp = f;
    }
    start = FALSE;
    if (a->list == f && !(a->flag & 0x10)) {
        start = TRUE;
    }
    OS_RestoreInterrupts(en);
    if (f->error != 3) {
        p = FSi_NextCommand(a, start);
        if (sync) {
            FSi_ExecuteSyncCommand(f);
            ret = (f->error == 0) ? TRUE : FALSE;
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

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

#pragma thumb on

static inline BOOL isLoaded_020cabbc(FSArchive *arc) {
    BOOL r;
    if (arc->flag & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

FSArchive *FS_FindArchive(const char *name, const char *s) {
    u32 en = OS_DisableInterrupts();
    FSArchive *arc;
    for (arc = (*(FSiArchiveState *)&sArchiveState_fs_archive).arc_list; arc != 0; arc = arc->next) {
        if (isLoaded_020cabbc(arc) != FALSE) {
            int len = FS_GetArchiveName((s32)arc);
            if (STD_CompareNString((const u8 *)len, name, (s32)s) == 0 && s[len] == 0) {
                break;
            }
        }
    }
    OS_RestoreInterrupts(en);
    return arc;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

#pragma thumb on

BOOL FS_SetCurrentDirectory(const char *path) {
    char buf[0x104];
    FSFile f;
    UnkArg_020cac10 arg;
    u32 id;
    BOOL ret = FALSE;
    UnkArc_020cabbc *arc;
    id = 0;
    arc = (UnkArc_020cabbc *)FS_NormalizePath(path, &id, buf);
    if (arc != 0) {
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.arc = (FSArchive *)arc;
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.own_id = 0;
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.index = 0;
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.pos = 0;
        STD_CopyLString(sCurrentDirPath_fs_archive, buf, 0x104);
        if (arc->table[4] != 0) {
            FS_InitFile((UnkStruct_020cb280 *)&f);
            f.argument = &arg;
            arg.id = id;
            arg.flag = 1;
            f.arc = (FSArchive *)arc;
            arg.path = buf;
            if (FSi_SendCommand(&f, 4, TRUE)) {
                (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.own_id = arg.result;
                STD_CopyLString(sCurrentDirPath_fs_archive, buf, 0x104);
            }
        }
        ret = TRUE;
    }
    return ret;
}

int FSi_CopyPathPart(char *dst, int n, const char *src, int max, BOOL *over) {
    int i;
    int lim = (n - 1 < max) ? n - 1 : max;
    for (i = 0; i < lim && src[i] != 0; i++) {
        dst[i] = src[i];
    }
    if (i < max && src[i] != 0) {
        *over = TRUE;
    }
    dst[i] = 0;
    return i;
}

#pragma thumb reset

/* archive object (list linked via next at +4, flags at +0x14) */

/* current-directory / archive-list globals at sArchiveState_fs_archive */

#pragma thumb on

static inline BOOL IsSep_020cacc4(u32 c) {
    BOOL r = TRUE;
    if (c != '/' && c != '\\') {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLead_020cacc4(const char *s) {
    BOOL r = FALSE;
    if ((u32)(((u8)s[0] ^ 0x20) - 0xa1) < 0x3c) {
        if (s[1] != 0x7f && (u8)(s[1] - 0x40) <= 0xbc) {
            r = TRUE;
        }
    }
    return r;
}

FSArchive *FS_NormalizePath(const char *path, u32 *id, char *buf) {
    FSArchive *arc;
    BOOL over;
    int pos;
    int i;

    pos = 0;
    over = FALSE;
    if ((*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.arc == 0) {
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.arc = (*(FSiArchiveState *)&sArchiveState_fs_archive).arc_list;
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.own_id = 0;
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.pos = 0;
        (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.index = 0;
        sCurrentDirPath_fs_archive[0] = 0;
    }
    if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
        path++;
        arc = (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.arc;
        if (id != 0) {
            *id = 0;
        }
    } else {
        i = 0;
        for (;;) {
            u32 c = (u8)path[i];
            if (c == 0 || c == '/' || c == '\\') {
                arc = (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.arc;
                if (id != 0) {
                    *id = (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.own_id;
                }
                if (buf != 0 && (*(FSiArchiveState *)&sArchiveState_fs_archive).current_dir_pos.own_id == 0 && sCurrentDirPath_fs_archive[0] != 0) {
                    pos += FSi_CopyPathPart(buf, 0x104, sCurrentDirPath_fs_archive, 0x104, &over);
                    pos += FSi_CopyPathPart(buf + pos, 0x104 - pos, data_02113a64, 1, &over);
                }
                break;
            } else if (c == ':') {
                arc = FS_FindArchive(path, (const char *)i);
                path += i + 1;
                if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
                    path++;
                }
                if (id != 0) {
                    *id = 0;
                }
                break;
            } else {
                i = i + 1 + (((c ^ 0x20) - 0xa1) < 0x3c ? 1 : 0);
            }
        }
    }
    if (buf != 0) {
        i = 0;
        while (!over) {
            char c = path[i];
            if (c != 0 && !IsSep_020cacc4((u8)c)) {
                i += IsLead_020cacc4(&path[i]) ? 2 : 1;
            } else {
                if (i == 0 || (i == 1 && path[0] == '.')) {
                } else if (i == 2 && path[0] == '.' && path[1] == '.') {
                    if (pos > 0) {
                        pos--;
                    }
                    pos = FSi_DecrementSjisPositionToSlash(buf, pos) + 1;
                } else {
                    pos += FSi_CopyPathPart(buf + pos, 0x104 - pos, path, i, &over);
                    if (c != 0) {
                        pos += FSi_CopyPathPart(buf + pos, 0x104 - pos, data_02113a64, 1, &over);
                    }
                }
                if (c == 0) {
                    break;
                }
                path += i + 1;
                i = 0;
            }
        }
        buf[pos] = 0;
        FSi_TrimSjisTrailingSlash(buf);
    }
    if (over) {
        arc = 0;
    }
    return arc;
}

void FS_InitArchive(u8 *p0) {
    MI_CpuFill8(p0, 0, 0x5c);
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

#pragma thumb reset


#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_file.h"
#include "engine/Resource/File.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct UnkArg_020cb2cc UnkArg_020cb2cc;
typedef struct UnkArg_020cb33c UnkArg_020cb33c;
typedef struct UnkStruct_020cb594_arg UnkStruct_020cb594_arg;
typedef struct W45PathArg W45PathArg;

struct UnkArg_020cb2cc {
    u32 id;
    char *path;
    u32 result;
    u32 flag;
};

struct W45PathArg {
    u32 id;
    char *path;
    u32 mode;
};

struct UnkArg_020cb33c {
    u32 id;
    u32 b;
};

struct UnkStruct_020cb594_arg { u32 a; u16 b; u16 c; u32 d; };

/* queued command object (0x020ca658 area) */

#pragma thumb on

static inline BOOL isBusy_020cb160(FSFile *p) {
    BOOL r;
    if (p->stat & 1) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_WaitAsync(FSFile *p) {
    BOOL r = FALSE;
    u32 en = OS_DisableInterrupts();
    if (isBusy_020cb160(p) != FALSE) {
        if (!(*(volatile u32 *)&p->stat & 0x44)) {
            r = TRUE;
        } else {
            r = FALSE;
        }
        if (r) {
            p->stat |= 4;
        }
    }
    OS_RestoreInterrupts(en);
    if (r) {
        FSi_ExecuteSyncCommand(p);
    } else {
        en = OS_DisableInterrupts();
        while (p->stat & 1) {
            OS_SleepThread((s32)((u8 *)&p->queue));
        }
        OS_RestoreInterrupts(en);
    }
    return p->error == 0;
}

int FSi_DecrementSjisPosition(const char *s, int len) {
    int i = len - 1;
    while (i > 0 && (u32)(((u8)s[i - 1] ^ 0x20) - 0xa1) < 0x3c) {
        i--;
    }
    return (len - 1) - ((len - 1 - i) & 1);
}

static inline BOOL isLead_020cb200(u32 c) {
    return ((u32)((c ^ 0x20) - 0xa1) < 0x3c) ? TRUE : FALSE;
}

int FSi_IncrementSjisPositionToSlash(const char *s, int i) {
    char c;
    while ((c = s[i]) != 0 && (u8)c != '/' && (u8)c != '\\') {
        i = i + 1 + isLead_020cb200(c & 0xff);
    }
    return i;
}

s32 FSi_DecrementSjisPositionToSlash(const u8 *s, s32 pos) {
    do { pos = FSi_DecrementSjisPosition(s, pos); } while (pos >= 0 && s[pos] != 0x2f && s[pos] != 0x5c); return pos;
}

int FSi_TrimSjisTrailingSlash(char *path) {
    int len = STD_GetStringLength(path);
    int i = FSi_DecrementSjisPosition(path, len);
    if (i >= 0 && ((u8)path[i] == '/' || (u8)path[i] == '\\')) {
        len = i;
        path[i] = 0;
    }
    return len;
}

void FS_InitFile(UnkStruct_020cb280 *o) {
    o->a8 = 0;
    o->a4 = 0;
    o->a0 = 0;
    o->bc = 0;
    o->b8 = 0;
    o->ac = 0;
    o->ac |= 0x2300;
    o->b0 = 0;
    o->b4 = 0;
}

void FS_CancelFile(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 v1 = 1;
    if ((*(u32 *)((u8 *)p0 + 0xc) & 1) == 0) {
        v1 = 0;
    }
    if (v1 != 0) {
        *(u32 *)((u8 *)p0 + 0xc) = (2 | *(u32 *)((u8 *)p0 + 0xc));
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x14) = (0x20 | *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x14));
    }
    OS_RestoreInterrupts(t0);
}

BOOL FS_ConvertPathToFileID(SpeechQueueEntry *out, const char *path) {
    char buf[0x118];
    FSFile f;
    UnkArg_020cb2cc arg;
    u32 id;
    BOOL ret = FALSE;
    void *arc;
    id = 0;
    arc = FS_NormalizePath(path, &id, buf);
    if (arc != 0) {
        FS_InitFile((UnkStruct_020cb280 *)&f);
        f.argument = &arg;
        arg.path = buf;
        arg.id = id;
        f.arc = arc;
        arg.flag = 0;
        if (FSi_SendCommand(&f, 4, TRUE)) {
            out->archive = arc;
            out->fileId = arg.result;
            ret = TRUE;
        }
    }
    return ret;
}

BOOL FS_OpenFileDirect(FSFile *f, void *arc, u32 b, u32 c, u32 a) {
    FSArgOpenFileDirect arg;
    f->arc = arc;
    f->argument = &arg;
    arg.top = b;
    arg.id = a;
    arg.mode = 0;
    arg.bottom = c;
    return FSi_SendCommand(f, 7, TRUE);
}

BOOL FS_OpenFileFast(FSFile *f, SpeechQueueEntry id) {
    BOOL r = FALSE;
    if (id.archive != 0) {
        UnkArg_020cb33c arg;
        f->arc = id.archive;
        f->argument = &arg;
        arg.id = id.fileId;
        arg.b = 0;
        r = FSi_SendCommand(f, 6, TRUE);
    }
    return r;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

BOOL FS_OpenFileEx(FSFile *f, const char *path, u32 mode) {
    char buf[0x118];
    W45PathArg arg;
    u32 id;
    BOOL ret = FALSE;
    void *arc;
    id = 0;
    arc = FS_NormalizePath(path, &id, buf);
    if (arc != NULL) {
        FS_InitFile((UnkStruct_020cb280 *)f);
        f->arc = arc;
        f->argument = &arg;
        arg.mode = mode;
        arg.id = id;
        arg.path = buf;
        if (FSi_SendCommand(f, 0xd, TRUE)) {
            ret = TRUE;
        } else {
            f->arc = NULL;
        }
    }
    return ret;
}

void FS_CloseFile(s32 p0) {
    FSi_SendCommand((FSFile *)p0, 8, 1);
}

void FS_SetSeekCache(FSFile *o, u32 a, u32 b) {
    u32 args[2];
    o->argument = args;
    args[0] = a;
    args[1] = b;
    FSi_SendCommand(o, 0x22, 1);
}
#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

u32 FS_GetFileLength(FSFile *f) {
    u32 v = 0;
    u32 tmp;
    if (!FSi_GetRomFatFileLength((u8 *)f, (s32)&v)) {
        f->argument = &tmp;
        tmp = 0;
        if (FSi_SendCommand(f, 0xf, TRUE)) {
            v = tmp;
        }
    }
    return v;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

u32 FS_GetFilePosition(FSFile *f) {
    u32 v = 0;
    u32 tmp;
    if (!FSi_GetRomFatFilePosition((u8 *)f, (s32)&v)) {
        f->argument = &tmp;
        tmp = 0;
        if (FSi_SendCommand(f, 0x10, TRUE)) {
            v = tmp;
        }
    }
    return v;
}

void FS_SeekFile(FSFile *o, u32 a, u32 b) {
    u32 args[2];
    o->argument = args;
    args[0] = a;
    args[1] = b;
    FSi_SendCommand(o, 0xe, 1);
}
#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on
s32 FS_ReadFile(FSFile *f, void *buf, s32 len) {
    struct { void *buf; s32 len; } arg;
    f->argument = &arg;
    arg.buf = buf;
    arg.len = len;
    if (FSi_SendCommand(f, 0, TRUE)) { len = arg.len; } else if (f->error == 6) { len = -1; } else { len = arg.len; } return len;
}
#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FS_ReadFileAsync(FSFile *f, void *buf, s32 len) {
    u32 end;
    u32 pos;
    if (FSi_GetRomFatFilePosition((u8 *)f, (s32)&pos) && FSi_GetRomFatFileLength((u8 *)f, (s32)&end)) {
        if (pos + len > end) {
            len = end - pos;
        }
    }
    {
        u32 *a = ((u32 *)&f->arg);
        f->argument = a;
        a[1] = len;
        ((u32 *)&f->arg)[0] = (u32)buf;
    }
    FSi_SendCommand(f, 0, FALSE);
    return len;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

BOOL FS_OpenDirectory(FSFile *f, const char *path, u32 mode) {
    char buf[0x118];
    W45PathArg arg;
    u32 id;
    BOOL ret = FALSE;
    void *arc;
    id = 0;
    arc = FS_NormalizePath(path, &id, buf);
    if (arc != NULL) {
        FS_InitFile((UnkStruct_020cb280 *)f);
        f->arc = arc;
        f->argument = &arg;
        arg.mode = mode;
        arg.id = id;
        arg.path = buf;
        if (FSi_SendCommand(f, 0x20, TRUE)) {
            ret = TRUE;
        } else {
            f->arc = NULL;
        }
    }
    return ret;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

BOOL FS_ReadDirectory(FSFile *f, u8 *entry) {
    u8 *arg;
    BOOL ret;
    f->argument = &arg;
    ret = FALSE;
    arg = entry;
    MI_CpuFill8(entry, 0, 4);
    *(s32 *)(entry + 0x16c) = -1;
    if (FSi_SendCommand(f, 3, TRUE)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

BOOL FS_SeekDir(FSFile *f, const UnkStruct_020cb558 *pos) {
    struct { u32 id; u32 pos; } arg;
    BOOL ret;
    arg.id = pos->own_id | (pos->index << 16);
    arg.pos = pos->pos;
    f->arc = pos->arc;
    f->argument = &arg;
    ret = FALSE;
    if (FSi_SendCommand(f, 2, TRUE)) {
        f->stat |= 0x20;
        ret = TRUE;
    }
    return ret;
}

void FS_RewindDir(FSFile *o) {
    UnkStruct_020cb594_arg a;
    a.a = (u32)o->arc;
    a.b = o->prop.dir.pos.own_id;
    a.d = 0;
    a.c = 0;
    FS_SeekDir(o, (const UnkStruct_020cb558 *)&a);
}
#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

void FSi_ConvertDirectoryEntry(UnkStruct_020cb5b4 *o, void *arc, u8 *e) {
    u32 id;
    o->name_len = *(u32 *)(e + 0x118);
    if (o->name_len > 0x7f) {
        o->name_len = 0x7f;
    }
    MI_CpuCopy8(e + 0x14, o->name, o->name_len);
    o->name[o->name_len] = 0;
    id = *(u32 *)(e + 0x16c);
    if (id == (u32)-1) {
        o->is_dir = 0;
        o->u.file_id = (u32)-1;
        o->arc = NULL;
    } else if (*(u32 *)(e + 0x11c) & 0x100) {
        o->is_dir = 1;
        o->u.d.own_id = id;
        o->u.d.index = id >> 16;
        o->pos = 0;
    } else {
        o->is_dir = 0;
        o->u.file_id = id;
        o->arc = arc;
    }
}

void FS_OpenFile(s32 p0, s32 p1) {
    FS_OpenFileEx((FSFile *)p0, (const char *)p1, 1);
}

void FS_GetLength(void) {
    ((s32 (*)())FS_GetFileLength)();
}

void FS_FindDir(s32 p0, s32 p1) {
    FS_OpenDirectory((FSFile *)p0, (const char *)p1, 1);
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

BOOL FS_ReadDir(FSFile *f, void *o) {
    u8 entry[0x170];
    BOOL ret = FALSE;
    if (FS_ReadDirectory(f, entry)) {
        FSi_ConvertDirectoryEntry(o, f->arc, entry);
        ret = TRUE;
    }
    return ret;
}

void FS_ChangeDir(void) {
    ((s32 (*)())FS_SetCurrentDirectory)();
}

#pragma thumb reset


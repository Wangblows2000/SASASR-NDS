#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_command.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_rom.h"
#include "libs/NitroSDK/fs/types.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct UnkRange_020cbe38 UnkRange_020cbe38;
typedef struct UnkSrc_020cbe38 UnkSrc_020cbe38;
typedef struct UnkStruct_020cb82c UnkStruct_020cb82c;
typedef struct UnkStruct_020cbce8_arc UnkStruct_020cbce8_arc;
typedef struct UnkStruct_020cbce8_vt UnkStruct_020cbce8_vt;
typedef struct UnkStruct_020cbf1c_out UnkStruct_020cbf1c_out;
typedef struct UnkStruct_020cc0c8 UnkStruct_020cc0c8;
typedef struct W45File_FSi_RomFatFindPath W45File_FSi_RomFatFindPath;
typedef struct W45Reader W45Reader;

struct W45Reader {
    void *arc;
    u32 pos;
};

struct UnkStruct_020cb82c {
    void *arc;      /* 0x00 */
    union {
        u32 file_id;
        struct { u16 own_id; u16 index; } d;
    } u;            /* 0x04 */
    u32 pos;        /* 0x08 */
    u32 is_dir;     /* 0x0c */
    u32 name_len;   /* 0x10 */
    char name[0x80];/* 0x14 */
};

struct UnkStruct_020cbce8_vt {
    u8 pad[0x20];
    s32 (*read)(UnkStruct_020cbce8_arc *arc, void *buf, u32 pos, u32 len);
    s32 (*write)(UnkStruct_020cbce8_arc *arc, void *buf, u32 pos, u32 len);
};

struct UnkStruct_020cbce8_arc {
    u8 pad[0x20];
    UnkStruct_020cbce8_vt *vt;
};

struct W45File_FSi_RomFatFindPath {
    struct W45File_FSi_RomFatFindPath *next;   /* 0x00 */
    void *unk04;            /* 0x04 */
    void *arc;              /* 0x08 */
    u32 stat;               /* 0x0c */
    void *arg;              /* 0x10 */
    s32 error;              /* 0x14 */
    u8 unk18[8];            /* 0x18 */
    FSDirPos dir;          /* 0x20 */
    u32 parent;             /* 0x2c */
    u32 prop[6];            /* 0x30 */
};

struct UnkStruct_020cbf1c_out {
    void *arc;
    union {
        u32 file_id;
        u16 own_id;
    } u;
    u32 pos;
};

struct UnkSrc_020cbe38 {
    UnkArc_020cbe38 *arc;
    u32 ofs;
};

struct UnkRange_020cbe38 {
    u32 top;
    u32 bottom;
};

struct UnkStruct_020cc0c8 {
    u32 unk0;
    s32 top;
    s32 bottom;
    s32 pos;
};

#pragma thumb on

s32 FSi_ReadTable(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p0 + 0x20);
    s32 v2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p0 + 0x20) + 0x1c);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p0 + 0x20) + 0x1c) != 0) {
        ((s32 (*)())MI_CpuCopy8)(*(u32 *)((u8 *)p0 + 0x4));
        v2 = 0;
    } else {
        s32 t3 = ((s32 (*)())*(u32 *)((u8 *)t1 + 0x20))(t0, p1, *(u32 *)((u8 *)p0 + 0x4), p2);
        s32 t4 = FSi_WaitForArchiveCompletion((FSFile *)*(u32 *)((u8 *)t0 + 0x8), t3);
        v2 = t4;
    }
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + (s32)p2);
    return v2;
}

void FSi_SeekDirDirect(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u16 *)((u8 *)p0 + 0x34) = p1;
    *(u32 *)((u8 *)p0 + 0x30) = t0;
    *(u16 *)((u8 *)p0 + 0x36) = 0;
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    FSi_TranslateCommand((FSFile *)p0, 2, 1);
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_SeekDirCommand(FSFile *f) {
    FSArchiveFNT e;
    W45Reader rd;
    void *arc = f->arc;
    u8 *fat = *(u8 **)((u8 *)arc + 0x20);
    FSDirPos *p = (FSDirPos *)((u32 *)&f->arg);
    s32 r;
    rd.arc = arc;
    rd.pos = *(u32 *)(fat + 0xc) + p->own_id * 8;
    r = FSi_ReadTable((u8 *)&rd, (s32)&e, 8);
    if (r == 0) {
        f->prop.dir.pos = *p;
        if (p->index == 0 && p->pos == 0) {
            f->prop.dir.pos.index = e.index;
            f->prop.dir.pos.pos = *(u32 *)(fat + 0xc) + e.start;
        }
        f->prop.file.pos = e.parent & 0xfff;
    }
    return r;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_ReadDirCommand(FSFile *f) {
    UnkStruct_020cb82c *o = *(UnkStruct_020cb82c **)((u32 *)&f->arg);
    W45Reader rd;
    u16 id;
    u8 b;
    s32 r;
    rd.arc = f->arc;
    rd.pos = f->prop.dir.pos.pos;
    r = FSi_ReadTable((u8 *)&rd, (s32)&b, 1);
    if (r != 0) {
        return r;
    }
    o->name_len = b & 0x7f;
    o->is_dir = (b >> 7) & 1;
    if (o->name_len == 0) {
        return 1;
    }
    if (((u32 *)&f->arg)[1] == 0) {
        r = FSi_ReadTable((u8 *)&rd, (s32)o->name, o->name_len);
        if (r != 0) {
            return r;
        }
        o->name[o->name_len] = 0;
    } else {
        rd.pos += o->name_len;
    }
    if (!o->is_dir) {
        o->arc = f->arc;
        o->u.file_id = f->prop.dir.pos.index;
        f->prop.dir.pos.index++;
    } else {
        r = FSi_ReadTable((u8 *)&rd, (s32)&id, 2);
        if (r == 0) {
            o->arc = f->arc;
            o->u.d.own_id = id & 0xfff;
            o->u.d.index = 0;
            o->pos = 0;
        }
    }
    if (r == 0) {
        f->prop.dir.pos.pos = rd.pos;
    }
    return r;
}

static inline int StrCmpNoCase(const char *s1, const char *s2, u32 n) {
    int d = 0;
    u32 i;
    for (i = 0; i < n; i++) {
        u32 a = (u8)(s1[i] - 'A');
        u32 b = (u8)(s2[i] - 'A');
        if (a <= 'Z' - 'A') {
            a += 'a' - 'A';
        }
        if (b <= 'Z' - 'A') {
            b += 'a' - 'A';
        }
        d = a - b;
        if (d != 0) {
            break;
        }
    }
    return d;
}

int FSi_FindPathCommand(UnkCmd_020cb8d8 *c) {
    BOOL isDir;
    UnkEntry_020cb8d8 entry;
    const char *path = c->path;
    BOOL wantDir = c->wantDir;

    FSi_TranslateCommand((FSFile *)c, 2, 1);
    while (*path) {
        int len = FSi_IncrementSjisPositionToSlash(path, 0);
        isDir = TRUE;
        if (!path[len] && !wantDir) {
            isDir = FALSE;
        }
        if (len == 0) {
            return 6;
        }
        if (path[0] == '.') {
            if (len == 1) {
                path += 1;
                goto next;
            }
            if (len == 2 && path[1] == '.') {
                if (c->cur.own_id != 0) {
                    FSi_SeekDirDirect((u8 *)c, c->parent);
                }
                path += 2;
                goto next;
            }
        } else if (path[0] == '*') {
            break;
        }
        if (len > 127) {
            return 11;
        }
        c->arg.rd.entry = &entry;
        c->arg.rd.skip = 0;
        for (;;) {
            if (FSi_TranslateCommand((FSFile *)c, 3, 1)) {
                return 11;
            }
            if (isDir != entry.isDir || len != entry.nameLen) {
                continue;
            }
            if (StrCmpNoCase(path, entry.name, len) == 0) {
                break;
            }
        }
        if (isDir) {
            c->arg.pos = entry.u.dir;
            path += len;
            FSi_TranslateCommand((FSFile *)c, 2, 1);
        } else {
            if (wantDir) {
                return 11;
            }
            *(UnkId_020cb8d8 *)c->out = entry.u.file;
            return 0;
        }
    next:
        path += (*path != 0) ? 1 : 0;
    }
    if (!wantDir) {
        return 11;
    }
    *(FSDirPos *)c->out = c->cur;
    return 0;
}

static inline BOOL IsDir_020cba40(volatile UnkCmd_020cba40 *c) {
    return (c->flags & 0x20) ? TRUE : FALSE;
}

int FSi_GetPathCommand(UnkCmd_020cba40 *o) {
    UnkEntry_020cba40 entry;
    UnkCmd_020cba40 tmp;
    u32 invalid;
    const char *name;
    void *arc;
    FSGetPathInfo *out;
    u32 i;
    u32 count;
    int len;
    char *buf;
    u32 fileId;
    u32 dirId;
    u32 cur;
    int n;
    int p;

    arc = o->arc;
    out = &o->arg.path;
    FS_InitFile((UnkStruct_020cb280 *)&tmp);
    tmp.arc = arc;
    if (IsDir_020cba40(o)) {
        dirId = o->cur.dir.ownId;
        fileId = 0x10000;
    } else {
        i = 0;
        count = 0;
        dirId = 0x10000;
        fileId = o->cur.fileId;
        invalid = 0x10000;
        do {
            FSi_SeekDirDirect((u8 *)&tmp, i);
            if (i == 0) {
                count = tmp.parent;
            }
            tmp.arg.rd.entry = &entry;
            tmp.arg.rd.skip = 1;
            while (FSi_TranslateCommand((FSFile *)&tmp, 3, 1) == 0) {
                if (entry.isDir == 0 && entry.u.file.id == fileId) {
                    dirId = tmp.cur.dir.ownId;
                    break;
                }
            }
        } while (dirId == invalid && ++i < count);
    }
    if (dirId == 0x10000) {
        out->total_len = 0;
        return 11;
    }
    cur = dirId;
    len = STD_GetStringLength(((const char * (*)(void *))FS_GetArchiveName)(arc)) + 2;
    FSi_SeekDirDirect((u8 *)&tmp, dirId);
    if (fileId != 0x10000) {
        len += entry.nameLen;
    }
    if (cur != 0) {
        do {
            FSi_SeekDirDirect((u8 *)&tmp, tmp.parent);
            tmp.arg.rd.entry = &entry;
            tmp.arg.rd.skip = 1;
            while (FSi_TranslateCommand((FSFile *)&tmp, 3, 1) == 0) {
                if (entry.isDir != 0 && entry.u.dir.ownId == cur) {
                    len += entry.nameLen + 1;
                    break;
                }
            }
            cur = tmp.cur.dir.ownId;
        } while (cur != 0);
    }
    out->total_len = len + 1;
    out->dir_id = dirId;
    buf = out->buf;
    if (buf != 0 && out->buf_len >= out->total_len) {
        int pos = out->total_len;
        name = ((const char * (*)(void *))FS_GetArchiveName)(arc);
        n = STD_GetStringLength(name);
        p = 0;
        MI_CpuCopy8(name, buf + p, n);
        p += n;
        MI_CpuCopy8(data_02113a6c, buf + p, 2);
        FSi_SeekDirDirect((u8 *)&tmp, dirId);
        if (fileId != 0x10000) {
            tmp.arg.rd.entry = &entry;
            tmp.arg.rd.skip = 0;
            while (FSi_TranslateCommand((FSFile *)&tmp, 3, 1) == 0) {
                if (entry.isDir == 0 && entry.u.file.id == fileId) {
                    break;
                }
            }
            n = entry.nameLen + 1;
            MI_CpuCopy8(entry.name, buf + pos - n, n);
            pos -= n;
        } else {
            *(buf + pos - 1) = 0;
            pos -= 1;
        }
        while (dirId != 0) {
            FSi_SeekDirDirect((u8 *)&tmp, tmp.parent);
            tmp.arg.rd.skip = 0;
            tmp.arg.rd.entry = &entry;
            *(buf + pos - 1) = '/';
            pos -= 1;
            while (FSi_TranslateCommand((FSFile *)&tmp, 3, 1) == 0) {
                if (entry.isDir != 0 && entry.u.dir.ownId == dirId) {
                    n = entry.nameLen;
                    MI_CpuCopy8(entry.name, buf + pos - n, n);
                    pos -= n;
                    break;
                }
            }
            dirId = tmp.cur.dir.ownId;
        }
    }
    return 0;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_OpenFileFastCommand(FSFile *f) {
    u32 e[2];
    W45Reader rd;
    void *arc = f->arc;
    u32 id = ((u32 *)&f->arg)[1];
    u8 *fat = *(u8 **)((u8 *)arc + 0x20);
    s32 r;
    if (id * 8 >= *(u32 *)(fat + 8)) {
        return 0xb;
    }
    rd.arc = arc;
    rd.pos = *(u32 *)(fat + 4) + id * 8;
    r = FSi_ReadTable((u8 *)&rd, (s32)e, 8);
    if (r == 0) {
        ((u32 *)&f->arg)[0] = e[0];
        ((u32 *)&f->arg)[1] = e[1];
        ((u32 *)&f->arg)[2] = id;
        r = FSi_TranslateCommand(f, 7, TRUE);
    }
    return r;
}

s32 FSi_OpenFileDirectCommand(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x30);
    *(u32 *)((u8 *)p0 + 0x24) = t0;
    *(u32 *)((u8 *)p0 + 0x2c) = t0;
    *(u32 *)((u8 *)p0 + 0x28) = *(u32 *)((u8 *)p0 + 0x34);
    *(u32 *)((u8 *)p0 + 0x20) = *(u32 *)((u8 *)p0 + 0x38);
    return 0;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_ReadFileCommand(FSFile *f) {
    UnkStruct_020cbce8_arc *const arc = (UnkStruct_020cbce8_arc *)f->arc;
    UnkStruct_020cbce8_vt *const ctx = arc->vt;
    const u32 pos = f->prop.file.pos;
    const u32 len = ((u32 *)&f->arg)[2];
    void *const buf = (void *)((u32 *)&f->arg)[0];
    f->prop.file.pos += len;
    return (*ctx->read)(arc, buf, pos, len);
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_WriteFileCommand(FSFile *f) {
    UnkStruct_020cbce8_arc *const arc = (UnkStruct_020cbce8_arc *)f->arc;
    UnkStruct_020cbce8_vt *const ctx = arc->vt;
    const u32 pos = f->prop.file.pos;
    const u32 len = ((u32 *)&f->arg)[2];
    void *const buf = (void *)((u32 *)&f->arg)[0];
    f->prop.file.pos += len;
    return (*ctx->write)(arc, buf, pos, len);
}

s32 FSi_CloseFileCommand(void) {
    return 0;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_TranslateCommand(FSFile *f, u32 cmd, BOOL block) {
    s32 r = 0x101;
    FSROMFATArchiveContext *a = *(FSROMFATArchiveContext **)((u8 *)f->arc + 0x20);
    u32 bit = 1 << cmd;
    if (a->proc_flag & bit) {
        r = a->proc(f, cmd);
        switch (r) {
        case 0:
        case 1:
        case 4:
        case 0x100:
            break;
        case 0x102:
            a->proc_flag &= ~bit;
            r = 0x101;
            break;
        }
    }
    if (r == 0x101) {
        if (cmd < 0xd) {
            r = fsi_default_command[cmd](f);
        } else {
            r = 4;
        }
    }
    if (block) {
        r = FSi_WaitForArchiveCompletion(f, r);
    }
    return r;
}

void FSi_RomFatReadFile(s32 p0, u8 *p1, s32 p2, u8 *p3) {
    s32 t0 = (*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x8) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0xc));
    s32 t1 = *(u32 *)p3;
    if ((u32)t1 > (u32)t0) {
        *(u32 *)p3 = t0;
    }
    *(u32 *)((u8 *)p1 + 0x30) = p2;
    *(u32 *)((u8 *)p1 + 0x34) = t1;
    *(u32 *)((u8 *)p1 + 0x38) = *(u32 *)p3;
    FSi_TranslateCommand((FSFile *)p1, 0, 0);
}

void FSi_RomFatWriteFile(s32 p0, u8 *p1, s32 p2, u8 *p3) {
    s32 t0 = (*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x8) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0xc));
    s32 t1 = *(u32 *)p3;
    if ((u32)t1 > (u32)t0) {
        *(u32 *)p3 = t0;
    }
    *(u32 *)((u8 *)p1 + 0x30) = p2;
    *(u32 *)((u8 *)p1 + 0x34) = t1;
    *(u32 *)((u8 *)p1 + 0x38) = *(u32 *)p3;
    FSi_TranslateCommand((FSFile *)p1, 1, 0);
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatSeekDirectory(void *arc, FSFile *f, u32 id, u32 pos) {
    FSDirPos *p = (FSDirPos *)((u32 *)&f->arg);
    s32 r;
    p->own_id = id;
    p->index = id >> 16;
    p->pos = pos;
    f->arc = arc;
    p->arc = arc;
    r = FSi_TranslateCommand(f, 2, TRUE);
    if (r == 0) {
        f->stat = (f->stat | 0x20) & ~0x10;
        f->arc = arc;
        f->userdata = &f->prop.dir.pos;
    }
    return r;
}

int FSi_RomFatReadDirectory(UnkArc_020cbe38 *arc, FSFile *c, FSDirectoryEntryInfo *out) {
    FSDirEntry entry;
    UnkRange_020cbe38 range;
    UnkSrc_020cbe38 src;
    int ret;

    {
        FSReadDirInfo *rd = &c->arg.readdir;
        rd->p_entry = &entry;
        rd->skip_string = 0;
    }
    ret = FSi_TranslateCommand(c, 3, 1);
    if (ret == 0) {
        out->shortname_length = 0;
        out->longname_length = entry.name_len;
        MI_CpuCopy8(entry.name, out->longname, out->longname_length);
        out->longname[out->longname_length] = 0;
        if (entry.is_directory) {
            out->attributes = 0x100;
            out->id = entry.u.dir_id.own_id | (entry.u.dir_id.index << 16);
            out->filesize = 0;
        } else {
            u32 id;
            UnkFat_020cbe38 *fat;
            out->attributes = 0;
            id = *(u32 *)&entry.u.dir_id.own_id;
            out->id = id;
            out->filesize = 0;
            fat = arc->fat;
            if (id * 8 < fat->fatSize) {
                src.arc = arc;
                src.ofs = fat->fatOfs + id * 8;
                if (FSi_ReadTable((u8 *)&src, (s32)&range, 8) == 0) {
                    out->filesize = range.bottom - range.top;
                    if (((BOOL (*)(UnkArc_020cbe38 *, u32))FSi_IsUnreadableRomOffset)(arc, range.top)) {
                        out->attributes |= 0x400;
                    }
                }
            }
        }
        ((u32 *)&out->unk_138)[0] = 0;
        ((u32 *)&out->unk_138)[1] = 0;
        ((u32 *)&out->unk_138)[2] = 0;
        ((u32 *)&out->unk_138)[3] = 0;
        ((u32 *)&out->unk_138)[4] = 0;
        ((u32 *)&out->unk_138)[5] = 0;
    }
    return ret;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatFindPath(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir) {
    W45File_FSi_RomFatFindPath tmp;
    UnkStruct_020cbf1c_out res;
    s32 r;
#define a ((FSFindPathInfo *)tmp.prop)
    FS_InitFile((UnkStruct_020cb280 *)&tmp);
    a->pos.own_id = dir_id;
    a->pos.index = 0;
    a->pos.pos = 0;
    a->find_directory = is_dir;
    a->result = &res;
    tmp.arc = arc;
    a->pos.arc = arc;
    a->path = path;
#undef a
    r = FSi_TranslateCommand((FSFile *)&tmp, 4, TRUE);
    if (r == 0) {
        if (is_dir) {
            *out = res.u.own_id;
        } else {
            *out = res.u.file_id;
        }
    }
    return r;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatGetPath(void *arc, FSFile *f, u32 unused, void *buf, u32 *len) {
    FSGetPathInfo *a = (FSGetPathInfo *)((u32 *)&f->arg);
    s32 r;
    ((u32 *)&f->arg)[0] = (u32)buf;
    a->total_len = 0;
    a->dir_id = 0;
    a->buf_len = *len;
    r = FSi_TranslateCommand(f, 5, TRUE);
    if (r == 0) {
        *len = a->buf_len;
    }
    return r;
}

s32 FSi_RomFatOpenFileFast(void *a, FSFile *o, void *b) {
    FSOpenFileFastInfo *sub = &o->arg.openfilefast;
    s32 r;
    sub->id.file_id = (u32)b;
    sub->id.arc = a;
    r = FSi_TranslateCommand(o, 6, 1);
    if (r == 0) {
        o->stat = (o->stat | 0x10) & ~0x20;
        o->arc = a;
        o->userdata = ((u8 *)&o->prop);
    }
    return r;
}
#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatOpenFileDirect(void *arc, FSFile *f, u32 top, u32 bottom, u32 *id) {
    u32 *a = ((u32 *)&f->arg);
    s32 r;
    ((u32 *)&f->arg)[0] = top;
    a[1] = bottom;
    a[2] = *id;
    r = FSi_TranslateCommand(f, 7, TRUE);
    if (r == 0) {
        f->stat = (f->stat | 0x10) & ~0x20;
        f->arc = arc;
        f->userdata = &f->prop.dir.pos;
    }
    return r;
}

s32 FSi_RomFatCloseFile(s32 p0, u8 *p1) {
    s32 t0 = FSi_TranslateCommand((FSFile *)p1, 8, 1);
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = (*(u32 *)((u8 *)p1 + 0xc) & ~0x30);
    return t0;
}

void FSi_RomFatActivate(void *arg) {
    FSFile s;
    FS_InitFile((UnkStruct_020cb280 *)&s);
    s.arc = arg;
    FSi_TranslateCommand(&s, 9, 0);
}

void FSi_RomFatIdle(void *arg) {
    FSFile s;
    FS_InitFile((UnkStruct_020cb280 *)&s);
    s.arc = arg;
    FSi_TranslateCommand(&s, 0xa, 0);
}

void FSi_RomFatSuspend(void *arg) {
    FSFile s;
    FS_InitFile((UnkStruct_020cb280 *)&s);
    s.arc = arg;
    FSi_TranslateCommand(&s, 0xb, 0);
}

void FSi_RomFatResume(void *arg) {
    FSFile s;
    FS_InitFile((UnkStruct_020cb280 *)&s);
    s.arc = arg;
    FSi_TranslateCommand(&s, 0xc, 0);
}
#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatOpenFile(void *arc, FSFile *f, u16 dir_id, const char *path, u32 x) {
    u32 id;
    s32 r = FSi_RomFatFindPath(arc, dir_id, path, &id, FALSE);
    if (r == 0) {
        r = ((s32 (*)(void *, FSFile *, u32, u32))FSi_RomFatOpenFileFast)(arc, f, id, x);
    }
    return r;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatSeekFile(void *arc, W45File_FSi_RomFatSeekFile *f, s32 *pos, u32 mode) {
    UnkStruct_020cc0c8 *p = (UnkStruct_020cc0c8 *)f->unk04;
    s32 v = *pos;
    switch (mode) {
    case 0:
        v += p->top;
        break;
    case 1:
    default:
        v += p->pos;
        break;
    case 2:
        v += p->bottom;
        break;
    }
    if (v < p->top || v > p->bottom) {
        return 6;
    }
    p->pos = v;
    *pos = v;
    return 0;
}

s32 FSi_RomFatGetFileLength(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x8) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x4));
    return 0;
}

s32 FSi_RomFatGetFilePosition(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0xc) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x4));
    return 0;
}

void FSi_RomFatUnmount(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x20);
    ((s32 (*)())FS_IsArchiveTableLoaded)();
    *(u32 *)t0 = 0;
    *(u32 *)((u8 *)t0 + 0x4) = 0;
    *(u32 *)((u8 *)t0 + 0x8) = 0;
    *(u32 *)((u8 *)t0 + 0xc) = 0;
    *(u32 *)((u8 *)t0 + 0x10) = 0;
    *(u32 *)((u8 *)t0 + 0x14) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
}

void FSi_RomFatGetArchiveCaps(s32 p0, u8 *p1) {
    *(u32 *)p1 = 0;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatOpenDirectory(void *arc, FSFile *f, u16 dir_id, const char *path) {
    u32 id = 0;
    s32 r = FSi_RomFatFindPath(arc, dir_id, path, &id, TRUE);
    if (r == 0) {
        r = FSi_RomFatSeekDirectory(arc, f, id, 0);
    }
    return r;
}

s32 FSi_RomFatCloseDirectory(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p1 + 0xc);
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = (t0 & ~0x30);
    return 0;
}

#pragma thumb reset

/* File/archive command object (0x020caXXX-0x020ceXXX module). */

#pragma thumb on

s32 FSi_RomFatGetPathInfo(void *arc, u32 dir_id, const char *path, FSPathInfo *o) {
    u32 id = 0;
    u32 e[2];
    W45Reader rd;
    s32 r = 5;
    MI_CpuFill8(o, 0, sizeof(*o));
    if (((s32 (*)(void *, u32, const char *, u32 *, BOOL))FSi_RomFatFindPath)(arc, dir_id, path, &id, TRUE) == 0) {
        o->attributes = 0x100;
        o->id = id;
        r = 0;
    } else if (((s32 (*)(void *, u32, const char *, u32 *, BOOL))FSi_RomFatFindPath)(arc, dir_id, path, &id, FALSE) == 0) {
        u8 *fat;
        o->attributes = 0;
        o->id = id;
        o->filesize = 0;
        fat = *(u8 **)((u8 *)arc + 0x20);
        if (id * 8 < *(u32 *)(fat + 8)) {
            rd.arc = arc;
            rd.pos = *(u32 *)(fat + 4) + id * 8;
            if (FSi_ReadTable((u8 *)&rd, (s32)e, 8) == 0) {
                o->filesize = e[1] - e[0];
                if (((BOOL (*)(void *, u32))FSi_IsUnreadableRomOffset)(arc, e[0])) {
                    o->attributes |= 0x400;
                }
            }
        }
        r = 0;
    }
    o->attributes |= 0x200;
    return r;
}

s32 FSi_RomFatGetArchiveResource(void *p, UnkStruct_020cc230 *o) {
    u8 *x = (u8 *)CARD_GetRomHeader();
    o->unk20 = 0;
    o->unk28 = 0;
    o->unk0 = *(u32 *)(x + 0x80);
    o->unk4 = 0;
    o->unk8 = 0;
    o->unk10 = 0x7fffffff;
    o->unk18 = 0x7fffffff;
    return 0;
}

s32 FSi_ReadMemCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = FS_GetArchiveOffset((u8 *)p0, p2);
    MI_CpuCopy8((const void *)t0, (void *)p1, p3);
    return 0;
}

s32 FSi_WriteMemCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = FS_GetArchiveOffset((u8 *)p0, p2);
    MI_CpuCopy8((const void *)p1, (void *)t0, p3);
    return 0;
}

void FS_LoadArchive(u8 *arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size, void *read, void *write) {
    FSROMFATArchiveContext *p = (FSROMFATArchiveContext *)(arc + 0x28);
    *(u32 *)(arc + 0x28) = base;
    p->fat_size = fat_size;
    p->fnt_size = fnt_size;
    p->fat = fat;
    p->fnt = fnt;
    p->fnt_bak = fnt;
    p->fat_bak = fat;
    p->read_func = read ? read : (void *)FSi_ReadMemCallback;
    p->write_func = write ? write : (void *)FSi_WriteMemCallback;
    p->load_mem = 0;
    ((void (*)(void *, void *, void *, u32))FS_MountArchive)(arc, p, sRomFatInterface_fs_romfat, 0);
}

void FS_UnloadArchive(void) {
    ((s32 (*)())FS_UnmountArchive)();
}

s32 FSi_GetRomFatFileLength(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x24);
    s32 v2 = 0;
    if (t1 == (s32)sRomFatInterface_fs_romfat) {
        s32 t3 = ((s32 (*)())FSi_RomFatGetFileLength)(t0, p0, p1, t1);
        s32 v4 = v2;
        if (t3 == 0) {
            v4 = 1;
        }
        v2 = v4;
    }
    return v2;
}

s32 FSi_GetRomFatFilePosition(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x24);
    s32 v2 = 0;
    if (t1 == (s32)sRomFatInterface_fs_romfat) {
        s32 t3 = ((s32 (*)())FSi_RomFatGetFilePosition)(t0, p0, p1, t1);
        s32 v4 = v2;
        if (t3 == 0) {
            v4 = 1;
        }
        v2 = v4;
    }
    return v2;
}

void FS_SetArchiveProc(FSArchive *o, s32 a, s32 b) {
    FSROMFATArchiveContext *s = &o->context;
    if (b == 0) {
        a = 0;
    } else if (a == 0) {
        b = 0;
    }
    s->proc = a;
    s->proc_flag = b;
}
#pragma thumb reset

/* file/command object queued on an archive (size 0x48) */

#pragma thumb on

static inline void Align(u32 *p) {
    *p += 32 + 31;
    *p &= ~31;
}

u32 FS_LoadArchiveTables(FSArchive *arc, void *buf, u32 size) {
    FSFile file;
    u32 need;
    FSROMFATArchiveContext *t;

    if (buf && FS_IsArchiveTableLoaded((u8 *)arc)) {
        FS_UnloadArchiveTables(arc);
    }
    t = arc->userdata;
    need = t->fat_size + t->fnt_size;
    Align(&need);
    if (need <= size) {
        u8 *p = (u8 *)(((u32)buf + 31) & ~31);
        FS_InitFile((UnkStruct_020cb280 *)&file);
        if (FS_OpenFileDirect(&file, arc, t->fat, t->fat + t->fat_size, (u32)-1)) {
            if (FS_ReadFile(&file, p, t->fat_size) < 0) {
                MI_CpuFill8(p, 0, t->fat_size);
            }
            FS_CloseFile((s32)&file);
        }
        t->fat = (u32)p;
        p += t->fat_size;
        if (FS_OpenFileDirect(&file, arc, t->fnt, t->fnt + t->fnt_size, (u32)-1)) {
            if (FS_ReadFile(&file, p, t->fnt_size) < 0) {
                MI_CpuFill8(p, 0, t->fnt_size);
            }
            FS_CloseFile((s32)&file);
        }
        t->fnt = (u32)p;
        t->load_mem = buf;
        arc->flag |= 4;
    }
    return need;
}

static inline BOOL IsLoaded(FSArchive *arc) {
    return (BOOL)((arc->flag & 2) != 0);
}

u32 FS_UnloadArchiveTables(FSArchive *arc) {
    u32 r = 0;
    if (IsLoaded(arc)) {
        FSROMFATArchiveContext *p = arc->userdata;
        BOOL suspended = FS_SuspendArchive(arc);
        if (FS_IsArchiveTableLoaded((u8 *)arc)) {
            arc->flag &= ~4;
            r = (u32)p->load_mem;
            p->fat = p->fat_bak;
            p->fnt = p->fnt_bak;
            p->load_mem = 0;
        }
        if (suspended) {
            FS_ResumeArchive(arc);
        }
    }
    return r;
}

s32 FS_GetArchiveBase(u8 *p0) {
    return *(u32 *)*(u32 *)((u8 *)p0 + 0x20);
}

s32 FS_GetArchiveOffset(u8 *p0, s32 p1) {
    return (*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + (s32)p1);
}

s32 FS_IsArchiveTableLoaded(u8 *p0) {
    if ((4 & *(u32 *)((u8 *)p0 + 0x14)) != 0) {
        return 1;
    }
    return 0;
}

s32 FS_GetFileImageTop(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x24);
}

#pragma thumb reset


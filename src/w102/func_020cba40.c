#include <nitro/types.h>

#pragma thumb on

typedef struct UnkPos_020cba40 {
    u32 arc;     /* 0x0 */
    u16 ownId;   /* 0x4 */
    u16 index;   /* 0x6 */
    u32 pos;     /* 0x8 */
} UnkPos_020cba40;

typedef struct UnkId_020cba40 {
    u32 arc;
    u32 id;
} UnkId_020cba40;

typedef struct UnkEntry_020cba40 {
    union {
        UnkPos_020cba40 dir;
        UnkId_020cba40 file;
    } u;               /* 0x00 */
    u32 isDir;         /* 0x0c */
    u32 nameLen;       /* 0x10 */
    char name[128];    /* 0x14 */
} UnkEntry_020cba40;

typedef struct UnkPathArg_020cba40 {
    char *buf;    /* 0x0 */
    u32 bufLen;   /* 0x4 */
    u16 len;      /* 0x8 */
    u16 dirId;    /* 0xa */
} UnkPathArg_020cba40;

typedef struct UnkCmd_020cba40 {
    u8 pad0[8];
    void *arc;             /* 0x08 */
    u32 flags;             /* 0x0c */
    u8 pad10[0x10];
    union {
        UnkPos_020cba40 dir;
        u32 fileId;
    } cur;                 /* 0x20 */
    u32 parent;            /* 0x2c */
    union {
        UnkPathArg_020cba40 path;
        struct {
            UnkEntry_020cba40 *entry;
            u32 skip;
        } rd;
    } arg;                 /* 0x30 */
    u8 pad3c[0x48 - 0x3c];
} UnkCmd_020cba40;

extern const char data_02113a6c[];

void func_020cb280(UnkCmd_020cba40 *c);
void func_020cb7b0(UnkCmd_020cba40 *c, u32 id);
int func_020cbd1c(UnkCmd_020cba40 *c, u32 cmd, BOOL sync);
const char *func_020cafb4(void *arc);
int func_020dad2c(const char *s);
void func_020d5208(const void *src, void *dst, u32 size);

static inline BOOL IsDir_020cba40(volatile UnkCmd_020cba40 *c) {
    return (c->flags & 0x20) ? TRUE : FALSE;
}

int func_020cba40(UnkCmd_020cba40 *o) {
    UnkEntry_020cba40 entry;
    UnkCmd_020cba40 tmp;
    u32 invalid;
    const char *name;
    void *arc;
    UnkPathArg_020cba40 *out;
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
    func_020cb280(&tmp);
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
            func_020cb7b0(&tmp, i);
            if (i == 0) {
                count = tmp.parent;
            }
            tmp.arg.rd.entry = &entry;
            tmp.arg.rd.skip = 1;
            while (func_020cbd1c(&tmp, 3, 1) == 0) {
                if (entry.isDir == 0 && entry.u.file.id == fileId) {
                    dirId = tmp.cur.dir.ownId;
                    break;
                }
            }
        } while (dirId == invalid && ++i < count);
    }
    if (dirId == 0x10000) {
        out->len = 0;
        return 11;
    }
    cur = dirId;
    len = func_020dad2c(func_020cafb4(arc)) + 2;
    func_020cb7b0(&tmp, dirId);
    if (fileId != 0x10000) {
        len += entry.nameLen;
    }
    if (cur != 0) {
        do {
            func_020cb7b0(&tmp, tmp.parent);
            tmp.arg.rd.entry = &entry;
            tmp.arg.rd.skip = 1;
            while (func_020cbd1c(&tmp, 3, 1) == 0) {
                if (entry.isDir != 0 && entry.u.dir.ownId == cur) {
                    len += entry.nameLen + 1;
                    break;
                }
            }
            cur = tmp.cur.dir.ownId;
        } while (cur != 0);
    }
    out->len = len + 1;
    out->dirId = dirId;
    buf = out->buf;
    if (buf != 0 && out->bufLen >= out->len) {
        int pos = out->len;
        name = func_020cafb4(arc);
        n = func_020dad2c(name);
        p = 0;
        func_020d5208(name, buf + p, n);
        p += n;
        func_020d5208(data_02113a6c, buf + p, 2);
        func_020cb7b0(&tmp, dirId);
        if (fileId != 0x10000) {
            tmp.arg.rd.entry = &entry;
            tmp.arg.rd.skip = 0;
            while (func_020cbd1c(&tmp, 3, 1) == 0) {
                if (entry.isDir == 0 && entry.u.file.id == fileId) {
                    break;
                }
            }
            n = entry.nameLen + 1;
            func_020d5208(entry.name, buf + pos - n, n);
            pos -= n;
        } else {
            *(buf + pos - 1) = 0;
            pos -= 1;
        }
        while (dirId != 0) {
            func_020cb7b0(&tmp, tmp.parent);
            tmp.arg.rd.skip = 0;
            tmp.arg.rd.entry = &entry;
            *(buf + pos - 1) = '/';
            pos -= 1;
            while (func_020cbd1c(&tmp, 3, 1) == 0) {
                if (entry.isDir != 0 && entry.u.dir.ownId == dirId) {
                    n = entry.nameLen;
                    func_020d5208(entry.name, buf + pos - n, n);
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

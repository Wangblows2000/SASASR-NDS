#include <nitro/types.h>

#pragma thumb on

typedef struct UnkPos_020cb8d8 {
    u32 arc;     /* 0x0 */
    u16 ownId;   /* 0x4 */
    u16 index;   /* 0x6 */
    u32 pos;     /* 0x8 */
} UnkPos_020cb8d8;

typedef struct UnkId_020cb8d8 {
    u32 arc;
    u32 id;
} UnkId_020cb8d8;

typedef struct UnkEntry_020cb8d8 {
    union {
        UnkPos_020cb8d8 dir;
        UnkId_020cb8d8 file;
    } u;               /* 0x00 */
    u32 isDir;         /* 0x0c */
    u32 nameLen;       /* 0x10 */
    char name[128];    /* 0x14 */
} UnkEntry_020cb8d8;

typedef struct UnkCmd_020cb8d8 {
    u8 pad0[0x20];
    UnkPos_020cb8d8 cur;   /* 0x20 */
    u32 parent;            /* 0x2c */
    union {
        UnkPos_020cb8d8 pos;
        struct {
            UnkEntry_020cb8d8 *entry;
            u32 skip;
        } rd;
    } arg;                 /* 0x30 */
    const char *path;      /* 0x3c */
    BOOL wantDir;          /* 0x40 */
    void *out;             /* 0x44 */
} UnkCmd_020cb8d8;

int FSi_TranslateCommand(UnkCmd_020cb8d8 *c, u32 cmd, BOOL sync);
int FSi_IncrementSjisPositionToSlash(const char *s, int i);
void FSi_SeekDirDirect(UnkCmd_020cb8d8 *c, u32 id);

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

    FSi_TranslateCommand(c, 2, 1);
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
                if (c->cur.ownId != 0) {
                    FSi_SeekDirDirect(c, c->parent);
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
            if (FSi_TranslateCommand(c, 3, 1)) {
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
            FSi_TranslateCommand(c, 2, 1);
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
    *(UnkPos_020cb8d8 *)c->out = c->cur;
    return 0;
}

#pragma thumb reset

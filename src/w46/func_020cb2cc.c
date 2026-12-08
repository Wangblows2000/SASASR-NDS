#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 id;
    char *path;
    u32 result;
    u32 flag;
} UnkArg_020cb2cc;

typedef struct {
    u8 pad0[8];
    void *arc;              /* 0x08 */
    u8 pad0c[0x10 - 0x0c];
    UnkArg_020cb2cc *arg;   /* 0x10 */
    u8 pad14[0x48 - 0x14];
} UnkFile_020cb2cc;

typedef struct {
    void *arc;
    u32 id;
} UnkFileID_020cb2cc;

void *func_020cacc4(const char *path, u32 *id, char *buf);
void func_020cb280(UnkFile_020cb2cc *f);
BOOL func_020caae4(UnkFile_020cb2cc *f, u32 cmd, BOOL block);

BOOL func_020cb2cc(UnkFileID_020cb2cc *out, const char *path) {
    char buf[0x118];
    UnkFile_020cb2cc f;
    UnkArg_020cb2cc arg;
    u32 id;
    BOOL ret = FALSE;
    void *arc;
    id = 0;
    arc = func_020cacc4(path, &id, buf);
    if (arc != 0) {
        func_020cb280(&f);
        f.arg = &arg;
        arg.path = buf;
        arg.id = id;
        f.arc = arc;
        arg.flag = 0;
        if (func_020caae4(&f, 4, TRUE)) {
            out->arc = arc;
            out->id = arg.result;
            ret = TRUE;
        }
    }
    return ret;
}

#pragma thumb reset

#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

typedef struct {
    u32 id;
    char *path;
    u32 result;
    u32 flag;
} UnkArg_020cac10;

typedef struct {
    u8 pad0[8];
    UnkArc_020cabbc *arc;   /* 0x08 */
    u8 pad0c[0x10 - 0x0c];
    UnkArg_020cac10 *arg;   /* 0x10 */
    u8 pad14[0x48 - 0x14];
} UnkFile_020cac10;

extern char data_0212935c[];
UnkArc_020cabbc *func_020cacc4(const char *path, u32 *id, char *buf);
void func_020dac84(char *dst, const char *src, u32 n);
void func_020cb280(UnkFile_020cac10 *f);
BOOL func_020caae4(UnkFile_020cac10 *f, u32 cmd, BOOL block);

BOOL func_020cac10(const char *path) {
    char buf[0x104];
    UnkFile_020cac10 f;
    UnkArg_020cac10 arg;
    u32 id;
    BOOL ret = FALSE;
    UnkArc_020cabbc *arc;
    id = 0;
    arc = func_020cacc4(path, &id, buf);
    if (arc != 0) {
        data_0212924c.arc = arc;
        data_0212924c.dirId = 0;
        data_0212924c.pad0a = 0;
        data_0212924c.pos = 0;
        func_020dac84(data_0212935c, buf, 0x104);
        if (arc->table[4] != 0) {
            func_020cb280(&f);
            f.arg = &arg;
            arg.id = id;
            arg.flag = 1;
            f.arc = arc;
            arg.path = buf;
            if (func_020caae4(&f, 4, TRUE)) {
                data_0212924c.dirId = arg.result;
                func_020dac84(data_0212935c, buf, 0x104);
            }
        }
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset

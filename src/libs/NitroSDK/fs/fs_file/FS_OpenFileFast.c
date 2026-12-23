#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *arc;
    u32 id;
} UnkFileID_020cb33c;

typedef struct {
    u32 id;
    u32 b;
} UnkArg_020cb33c;

typedef struct {
    u8 pad0[8];
    void *arc;             /* 0x08 */
    u8 pad0c[4];
    UnkArg_020cb33c *arg;  /* 0x10 */
} UnkFile_020cb33c;

BOOL FSi_SendCommand(UnkFile_020cb33c *f, u32 cmd, BOOL block);

BOOL FS_OpenFileFast(UnkFile_020cb33c *f, UnkFileID_020cb33c id) {
    BOOL r = FALSE;
    if (id.arc != 0) {
        UnkArg_020cb33c arg;
        f->arc = id.arc;
        f->arg = &arg;
        arg.id = id.id;
        arg.b = 0;
        r = FSi_SendCommand(f, 6, TRUE);
    }
    return r;
}

#pragma thumb reset

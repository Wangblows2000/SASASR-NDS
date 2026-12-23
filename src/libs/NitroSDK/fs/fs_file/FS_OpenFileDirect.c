#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} UnkArg_020cb318;

typedef struct {
    u8 pad0[8];
    void *arc;             /* 0x08 */
    u8 pad0c[4];
    UnkArg_020cb318 *arg;  /* 0x10 */
} UnkFile_020cb318;

BOOL FSi_SendCommand(UnkFile_020cb318 *f, u32 cmd, BOOL block);

BOOL FS_OpenFileDirect(UnkFile_020cb318 *f, void *arc, u32 b, u32 c, u32 a) {
    UnkArg_020cb318 arg;
    f->arc = arc;
    f->arg = &arg;
    arg.b = b;
    arg.a = a;
    arg.d = 0;
    arg.c = c;
    return FSi_SendCommand(f, 7, TRUE);
}

#pragma thumb reset

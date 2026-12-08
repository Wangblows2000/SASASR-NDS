#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef s32 (*W45Cmd)(W45File *f);
extern W45Cmd data_020fe484[];
s32 func_020ca6c0(W45File *f, s32 r);

typedef struct {
    u8 pad[0x2c];
    s32 (*proc)(W45File *f, u32 cmd);
    u32 flags;
} UnkStruct_020cbd1c;

s32 func_020cbd1c(W45File *f, u32 cmd, BOOL block) {
    s32 r = 0x101;
    UnkStruct_020cbd1c *a = *(UnkStruct_020cbd1c **)((u8 *)f->arc + 0x20);
    u32 bit = 1 << cmd;
    if (a->flags & bit) {
        r = a->proc(f, cmd);
        switch (r) {
        case 0:
        case 1:
        case 4:
        case 0x100:
            break;
        case 0x102:
            a->flags &= ~bit;
            r = 0x101;
            break;
        }
    }
    if (r == 0x101) {
        if (cmd < 0xd) {
            r = data_020fe484[cmd](f);
        } else {
            r = 4;
        }
    }
    if (block) {
        r = func_020ca6c0(f, r);
    }
    return r;
}

#pragma thumb reset

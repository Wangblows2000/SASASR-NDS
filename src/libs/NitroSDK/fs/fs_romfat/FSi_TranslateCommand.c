#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef s32 (*W45Cmd)(W45File *f);
extern W45Cmd fsi_default_command[];
s32 FSi_WaitForArchiveCompletion(W45File *f, s32 r);

typedef struct {
    u8 pad[0x2c];
    s32 (*proc)(W45File *f, u32 cmd);
    u32 flags;
} UnkStruct_020cbd1c;

s32 FSi_TranslateCommand(W45File *f, u32 cmd, BOOL block) {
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

#pragma thumb reset

#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef struct UnkStruct_020cbce8_arc UnkStruct_020cbce8_arc;
typedef struct {
    u8 pad[0x20];
    s32 (*read)(UnkStruct_020cbce8_arc *arc, void *buf, u32 pos, u32 len);
    s32 (*write)(UnkStruct_020cbce8_arc *arc, void *buf, u32 pos, u32 len);
} UnkStruct_020cbce8_vt;

struct UnkStruct_020cbce8_arc {
    u8 pad[0x20];
    UnkStruct_020cbce8_vt *vt;
};
s32 FSi_WriteFileCommand(W45File *f) {
    UnkStruct_020cbce8_arc *const arc = (UnkStruct_020cbce8_arc *)f->arc;
    UnkStruct_020cbce8_vt *const ctx = arc->vt;
    const u32 pos = f->parent;
    const u32 len = f->prop[2];
    void *const buf = (void *)f->prop[0];
    f->parent += len;
    return (*ctx->write)(arc, buf, pos, len);
}

#pragma thumb reset

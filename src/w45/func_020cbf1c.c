#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 func_020cbd1c(W45File *f, u32 cmd, BOOL block);

typedef struct {
    W45DirPos pos;
    const char *path;
    BOOL is_dir;
    void *result;
} UnkStruct_020cbf1c;

typedef struct {
    void *arc;
    union {
        u32 file_id;
        u16 own_id;
    } u;
    u32 pos;
} UnkStruct_020cbf1c_out;

s32 func_020cbf1c(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir) {
    W45File tmp;
    UnkStruct_020cbf1c_out res;
    s32 r;
#define a ((UnkStruct_020cbf1c *)tmp.prop)
    func_020cb280(&tmp);
    a->pos.own_id = dir_id;
    a->pos.index = 0;
    a->pos.pos = 0;
    a->is_dir = is_dir;
    a->result = &res;
    tmp.arc = arc;
    a->pos.arc = arc;
    a->path = path;
#undef a
    r = func_020cbd1c(&tmp, 4, TRUE);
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

#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef struct {
    void *arc;      /* 0x00 */
    union {
        u32 file_id;
        struct { u16 own_id; u16 index; } d;
    } u;            /* 0x04 */
    u32 pos;        /* 0x08 */
    u32 is_dir;     /* 0x0c */
    u32 name_len;   /* 0x10 */
    char name[0x80];/* 0x14 */
} UnkStruct_020cb82c;

s32 FSi_ReadDirCommand(W45File *f) {
    UnkStruct_020cb82c *o = *(UnkStruct_020cb82c **)f->prop;
    W45Reader rd;
    u16 id;
    u8 b;
    s32 r;
    rd.arc = f->arc;
    rd.pos = f->dir.pos;
    r = FSi_ReadTable(&rd, &b, 1);
    if (r != 0) {
        return r;
    }
    o->name_len = b & 0x7f;
    o->is_dir = (b >> 7) & 1;
    if (o->name_len == 0) {
        return 1;
    }
    if (f->prop[1] == 0) {
        r = FSi_ReadTable(&rd, o->name, o->name_len);
        if (r != 0) {
            return r;
        }
        o->name[o->name_len] = 0;
    } else {
        rd.pos += o->name_len;
    }
    if (!o->is_dir) {
        o->arc = f->arc;
        o->u.file_id = f->dir.index;
        f->dir.index++;
    } else {
        r = FSi_ReadTable(&rd, &id, 2);
        if (r == 0) {
            o->arc = f->arc;
            o->u.d.own_id = id & 0xfff;
            o->u.d.index = 0;
            o->pos = 0;
        }
    }
    if (r == 0) {
        f->dir.pos = rd.pos;
    }
    return r;
}

#pragma thumb reset

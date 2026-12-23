#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

void MI_CpuCopy8(const void *src, void *dst, u32 n);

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
} UnkStruct_020cb5b4;

void FSi_ConvertDirectoryEntry(UnkStruct_020cb5b4 *o, void *arc, u8 *e) {
    u32 id;
    o->name_len = *(u32 *)(e + 0x118);
    if (o->name_len > 0x7f) {
        o->name_len = 0x7f;
    }
    MI_CpuCopy8(e + 0x14, o->name, o->name_len);
    o->name[o->name_len] = 0;
    id = *(u32 *)(e + 0x16c);
    if (id == (u32)-1) {
        o->is_dir = 0;
        o->u.file_id = (u32)-1;
        o->arc = NULL;
    } else if (*(u32 *)(e + 0x11c) & 0x100) {
        o->is_dir = 1;
        o->u.d.own_id = id;
        o->u.d.index = id >> 16;
        o->pos = 0;
    } else {
        o->is_dir = 0;
        o->u.file_id = id;
        o->arc = arc;
    }
}

#pragma thumb reset

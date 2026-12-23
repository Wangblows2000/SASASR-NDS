#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

void MI_CpuFill8(void *dst, int v, u32 n);
s32 FSi_RomFatFindPath(void *arc, u32 dir_id, const char *path, u32 *out, BOOL is_dir);
BOOL FSi_IsUnreadableRomOffset(void *arc, u32 pos);

typedef struct {
    u32 attr;
    u8 pad[0x48];
    u32 size;
    u32 id;
} UnkStruct_020cc184;

s32 FSi_RomFatGetPathInfo(void *arc, u32 dir_id, const char *path, UnkStruct_020cc184 *o) {
    u32 id = 0;
    u32 e[2];
    W45Reader rd;
    s32 r = 5;
    MI_CpuFill8(o, 0, sizeof(*o));
    if (FSi_RomFatFindPath(arc, dir_id, path, &id, TRUE) == 0) {
        o->attr = 0x100;
        o->id = id;
        r = 0;
    } else if (FSi_RomFatFindPath(arc, dir_id, path, &id, FALSE) == 0) {
        u8 *fat;
        o->attr = 0;
        o->id = id;
        o->size = 0;
        fat = *(u8 **)((u8 *)arc + 0x20);
        if (id * 8 < *(u32 *)(fat + 8)) {
            rd.arc = arc;
            rd.pos = *(u32 *)(fat + 4) + id * 8;
            if (FSi_ReadTable(&rd, e, 8) == 0) {
                o->size = e[1] - e[0];
                if (FSi_IsUnreadableRomOffset(arc, e[0])) {
                    o->attr |= 0x400;
                }
            }
        }
        r = 0;
    }
    o->attr |= 0x200;
    return r;
}

#pragma thumb reset

#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    UnkArc_020cabbc *arc; /* 0x08 */
    u8 pad0c[0x48 - 0x0c];
} UnkFile_020cafc0;

void FS_InitFile(UnkFile_020cafc0 *f);
s32 FSi_InvokeCommand(UnkFile_020cafc0 *f, u32 cmd);

BOOL FS_MountArchive(UnkArc_020cabbc *arc, u32 base, u32 *table) {
    UnkFile_020cafc0 f;
    *(u32 *)((u8 *)arc + 0x20) = base;
    arc->table = table;
    FS_InitFile(&f);
    f.arc = arc;
    FSi_InvokeCommand(&f, 0x11);
    arc->flags |= 2;
    return TRUE;
}

#pragma thumb reset

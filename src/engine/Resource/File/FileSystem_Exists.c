// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020052e4_File {
    u8 unk0[0x48];
} UnkStruct_020052e4_File;

void FS_InitFile(UnkStruct_020052e4_File *f);
BOOL FS_OpenFile(UnkStruct_020052e4_File *f, const char *path);
BOOL FS_CloseFile(UnkStruct_020052e4_File *f);

static inline BOOL OpenFile(UnkStruct_020052e4_File *f, const char *path) {
    return FS_OpenFile(f, path) ? TRUE : FALSE;
}

BOOL FileSystem_Exists(const char *path) {
    UnkStruct_020052e4_File f;

    FS_InitFile(&f);
    if (!OpenFile(&f, path)) {
        return FALSE;
    }
    FS_CloseFile(&f);
    return TRUE;
}

#pragma thumb reset

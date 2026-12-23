#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

typedef struct {
    u32 id;
    char *path;
    u32 result;
    u32 flag;
} UnkArg_020cac10;

typedef struct {
    u8 pad0[8];
    UnkArc_020cabbc *arc;   /* 0x08 */
    u8 pad0c[0x10 - 0x0c];
    UnkArg_020cac10 *arg;   /* 0x10 */
    u8 pad14[0x48 - 0x14];
} UnkFile_020cac10;

extern char sCurrentDirPath_fs_archive[];
UnkArc_020cabbc *FS_NormalizePath(const char *path, u32 *id, char *buf);
void STD_CopyLString(char *dst, const char *src, u32 n);
void FS_InitFile(UnkFile_020cac10 *f);
BOOL FSi_SendCommand(UnkFile_020cac10 *f, u32 cmd, BOOL block);

BOOL FS_SetCurrentDirectory(const char *path) {
    char buf[0x104];
    UnkFile_020cac10 f;
    UnkArg_020cac10 arg;
    u32 id;
    BOOL ret = FALSE;
    UnkArc_020cabbc *arc;
    id = 0;
    arc = FS_NormalizePath(path, &id, buf);
    if (arc != 0) {
        sArchiveState_fs_archive.arc = arc;
        sArchiveState_fs_archive.dirId = 0;
        sArchiveState_fs_archive.pad0a = 0;
        sArchiveState_fs_archive.pos = 0;
        STD_CopyLString(sCurrentDirPath_fs_archive, buf, 0x104);
        if (arc->table[4] != 0) {
            FS_InitFile(&f);
            f.arg = &arg;
            arg.id = id;
            arg.flag = 1;
            f.arc = arc;
            arg.path = buf;
            if (FSi_SendCommand(&f, 4, TRUE)) {
                sArchiveState_fs_archive.dirId = arg.result;
                STD_CopyLString(sCurrentDirPath_fs_archive, buf, 0x104);
            }
        }
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset

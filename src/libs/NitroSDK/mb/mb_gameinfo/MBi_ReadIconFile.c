#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x48];
} FSFile_w48;

void FS_InitFile(FSFile_w48 *f);
BOOL FS_OpenFileEx(FSFile_w48 *f, const void *name, u32 mode);
u32 FS_GetFileLength(FSFile_w48 *f);
BOOL FS_CloseFile(FSFile_w48 *f);
s32 FS_ReadFile(FSFile_w48 *f, void *buf, s32 len);

BOOL MBi_ReadIconFile(const void *name, u8 *dst, BOOL big) {
    FSFile_w48 file;
    u32 size = big ? 0x200 : 0x20;
    BOOL ret;
    if (big) {
        dst += 0x20;
    }
    if (name == NULL) {
        return FALSE;
    }
    FS_InitFile(&file);
    ret = TRUE;
    if (!FS_OpenFileEx(&file, name, 1)) {
        return FALSE;
    }
    if (size != FS_GetFileLength(&file)) {
        FS_CloseFile(&file);
        return FALSE;
    }
    FS_ReadFile(&file, dst, size);
    FS_CloseFile(&file);
    return ret;
}

#pragma thumb reset

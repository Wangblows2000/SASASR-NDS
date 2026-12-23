#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0x48];
} UnkFile_w29;

typedef struct {
    u8 f0[0x2c];
    u8 f2c[0x1b144 - 0x2c];
    void *f1b144;
} UnkMb_w29;

extern UnkMb_w29 *sWork_mov_mbp;
void FS_InitFile(UnkFile_w29 *f);
BOOL FS_OpenFile(UnkFile_w29 *f, u32 id);
BOOL MB_GetSegmentLength(UnkFile_w29 *f);
BOOL MB_ReadSegment(UnkFile_w29 *f, void *buf, u32 size);
BOOL MB_RegisterFile(u32 *p, void *buf);
void FS_CloseFile(UnkFile_w29 *f);

BOOL DWCi_MOV_MBP_RegistFile(u32 *p) {
    UnkFile_w29 file;
    UnkFile_w29 *fp;
    BOOL ret = FALSE;
    if (*p == 0) {
        fp = NULL;
    } else {
        fp = &file;
        FS_InitFile(fp);
        if (!FS_OpenFile(fp, *p)) {
            return FALSE;
        }
    }
    if (MB_GetSegmentLength(fp)) {
        sWork_mov_mbp->f1b144 = sWork_mov_mbp->f2c;
        if (sWork_mov_mbp->f1b144 != NULL && MB_ReadSegment(fp, sWork_mov_mbp->f1b144, 0x10000) &&
            MB_RegisterFile(p, sWork_mov_mbp->f1b144)) {
            ret = TRUE;
        }
    }
    if (fp == &file) {
        FS_CloseFile(&file);
    }
    return ret;
}

#pragma thumb reset

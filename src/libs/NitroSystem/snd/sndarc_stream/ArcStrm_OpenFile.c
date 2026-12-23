#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *arc;
    u32 id;
} UnkFileID_020c9250;

int NNS_SndArcReadFile(u32 idx, void *dst, int size, u32 ofs);
void SndArc_GetFileID(UnkFileID_020c9250 *id);
BOOL FS_OpenFileFast(void *file, UnkFileID_020c9250 id);
const char *SndArc_GetFilePath(void);
void *SndArc_GetSeekCacheBuffer(void);
void *SndArc_GetSeekCacheSize(void);
BOOL FS_OpenFileEx(void *file, const char *path, u32 mode);
BOOL FS_SetSeekCache(void *file, void *a, void *b);
u32 NNS_SndArcGetFileOffset(u32 idx);

BOOL ArcStrm_OpenFile(u8 *o, u32 idx) {
    if (NNS_SndArcReadFile(idx, o + 0xb0, 0x40, 0) != 0x40) {
        return FALSE;
    }
    {
        UnkFileID_020c9250 id;
        SndArc_GetFileID(&id);
        if (!FS_OpenFileFast(o + 0x64, id)) {
            const char *path = SndArc_GetFilePath();
            void *a;
            void *b;
            BOOL r1;
            BOOL r2;
            if (path == 0) {
                return FALSE;
            }
            a = SndArc_GetSeekCacheBuffer();
            b = SndArc_GetSeekCacheSize();
            if (a == 0) {
                return FALSE;
            }
            if (b == 0) {
                return FALSE;
            }
            r1 = FS_OpenFileEx(o + 0x64, path, 1);
            r2 = FS_SetSeekCache(o + 0x64, a, b);
            if (!r1) {
                return FALSE;
            }
            if (!r2) {
                return FALSE;
            }
        }
    }
    *(u32 *)(o + 0xac) = NNS_SndArcGetFileOffset(idx);
    return TRUE;
}

#pragma thumb reset

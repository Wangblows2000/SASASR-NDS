#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

BOOL NNS_SndArcInitWithResult(W44StrmFile *p, const char *path, u32 a, u32 b) {
    p->symb = NULL;
    p->fat = NULL;
    p->info = NULL;
    p->f9c = 0;
    if (!FS_ConvertPathToFileID(&p->fileId, path)) {
        return FALSE;
    }
    FS_InitFile(p->file);
    if (!FS_OpenFileFast(p->file, p->fileId)) {
        return FALSE;
    }
    p->opened = 1;
    if (!SndArc_ReadHeaders(p, a, b)) {
        return FALSE;
    }
    sCurrent = p;
    return TRUE;
}

#pragma thumb reset

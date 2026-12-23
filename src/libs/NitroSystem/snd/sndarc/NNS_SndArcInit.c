#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

void NNS_SndArcInit(W44StrmFile *p, const char *path, u32 a, u32 b) {
    p->symb = NULL;
    p->fat = NULL;
    p->info = NULL;
    p->f9c = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f8c = 0;
    if (FS_ConvertPathToFileID(&p->fileId, path)) {
        FS_InitFile(p->file);
        if (!FS_OpenFileFast(p->file, p->fileId)) {
            return;
        }
    } else {
        p->fileId.id = (u32)-1;
        p->fileId.arc = NULL;
        if (!FS_OpenFileEx(p->file, path, 1)) {
            return;
        }
    }
    p->opened = 1;
    if (SndArc_ReadHeaders(p, a, b)) {
        sCurrent = p;
    }
}

#pragma thumb reset

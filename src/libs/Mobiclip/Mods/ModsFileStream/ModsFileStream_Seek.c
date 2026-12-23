// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    u32 f8;
    void *fc;
    u8 f10;
} UnkStruct_0206037c;

void FS_WaitAsync(void *p);
BOOL FS_SeekFile(void *p, u32 x, u32 y);

BOOL ModsFileStream_Seek(UnkStruct_0206037c *p, u32 x) {
    if (p->f10 == 1) {
        FS_WaitAsync(p->fc);
        p->f10 = 0;
    }
    if (!FS_SeekFile(p->fc, x, 0)) {
        return FALSE;
    }
    p->f8 = x;
    return TRUE;
}

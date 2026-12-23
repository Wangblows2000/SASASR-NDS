#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    void *f8;
    u8 padc[4];
    u8 f10;
    u8 pad11[0xf];
    s32 f20;
    u8 pad24[4];
    s32 f28;
} UnkStruct_02056eac;

void *Audio_Alloc(s32 size, s32 a, s32 b);
void FS_InitFile(void *p);
BOOL FS_OpenFile(void *p, void *q);
s32 FS_GetLength(void *p);

#pragma thumb on
s32 AudioFile_OpenPath(UnkStruct_02056eac *o, void *src, s32 mode) {
    void *buf;
    if (src != NULL) {
        switch (mode) {
        case 1:
        case 2:
            break;
        case 4:
            return 1;
        }
        buf = Audio_Alloc(0x48, 1, 0);
        if (buf == NULL) {
            return 1;
        }
        FS_InitFile(buf);
        if (!FS_OpenFile(buf, src)) {
            return 1;
        }
        o->f10 = 0;
        o->f20 = 0;
        if (o->f28 == 0) {
            o->f28 = FS_GetLength(buf);
        }
        o->f8 = buf;
        return 0;
    }
    o->f8 = NULL;
    return 1;
}
#pragma thumb reset

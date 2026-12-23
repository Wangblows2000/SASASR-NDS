#include <nitro/types.h>

#pragma thumb on

u32 FS_GetFilePosition(void *f);
s32 FS_ReadFile(void *f, void *buf, s32 len);
BOOL FS_SeekFile(void *f, s32 off, s32 whence);

typedef struct {
    u8 pad0[0x2c];
    u32 arm9_size;
    u8 pad30[0xc];
    u32 arm7_size;
    u8 pad40[0x20];
} UnkStruct_020d2020;

u32 MB_GetSegmentLength(void *file) {
    u8 buf[0x60];
    UnkStruct_020d2020 *hdr = NULL;
    u32 len = 0;
    if (file != NULL) {
        u32 pos = FS_GetFilePosition(file);
        if ((u32)FS_ReadFile(file, buf, 0x60) >= 0x60) {
            hdr = (UnkStruct_020d2020 *)buf;
        }
        FS_SeekFile(file, pos, 0);
    } else {
        hdr = (UnkStruct_020d2020 *)0x02fffe00;
    }
    if (hdr != NULL) {
        len = hdr->arm9_size + 0x268 + hdr->arm7_size;
        if (len < 0x10000) {
            len = 0x10000;
        }
    }
    return len;
}

#pragma thumb reset

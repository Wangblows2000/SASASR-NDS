#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *h;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    void *e;
    u32 f;
} UnkStruct_02129460;

extern UnkStruct_02129460 sRomArchive_fs_overlay;
extern u8 fsi_def_digest_key[];
extern u8 data_02113a68[];
s32 OS_GetBootType(void);
void *FS_FindArchive(void *p, s32 n);

void FSi_InitOverlay(void) {
    if (OS_GetBootType() == 2) {
        sRomArchive_fs_overlay.a = -1;
        sRomArchive_fs_overlay.b = 0;
        sRomArchive_fs_overlay.c = -1;
        sRomArchive_fs_overlay.d = 0;
    } else {
        sRomArchive_fs_overlay.a = 0;
        sRomArchive_fs_overlay.b = 0;
        sRomArchive_fs_overlay.c = 0;
        sRomArchive_fs_overlay.d = 0;
    }
    sRomArchive_fs_overlay.e = fsi_def_digest_key;
    sRomArchive_fs_overlay.f = 0x40;
    sRomArchive_fs_overlay.h = FS_FindArchive(data_02113a68, 3);
}

#pragma thumb reset

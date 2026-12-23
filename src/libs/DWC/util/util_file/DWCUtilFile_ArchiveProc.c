#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xe4];
    u16 fe4;
} UnkStruct_0212038c;

extern UnkStruct_0212038c *sWork_util_file;
extern void CARD_LockRom(u16 v);
extern void CARD_UnlockRom(u16 v);

s32 DWCUtilFile_ArchiveProc(void *p, s32 event) {
    switch (event) {
    case 9:
        CARD_LockRom(sWork_util_file->fe4);
        return 0;
    case 10:
        CARD_UnlockRom(sWork_util_file->fe4);
        return 0;
    case 1:
        return 4;
    }
    return 0x102;
}

#pragma thumb reset

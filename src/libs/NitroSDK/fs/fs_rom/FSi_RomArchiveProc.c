#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
} UnkStruct_0212947c;

extern UnkStruct_0212947c fsi_default_dma_no;
void CARD_LockRom(u16 v);
void CARD_UnlockRom(u16 v);

s32 FSi_RomArchiveProc(void *arc, u32 cmd) {
    switch (cmd) {
    case 9:
        CARD_LockRom(fsi_default_dma_no.unk4);
        return 0;
    case 10:
        CARD_UnlockRom(fsi_default_dma_no.unk4);
        return 0;
    case 1:
        return 4;
    default:
        return 0x102;
    }
}

#pragma thumb reset

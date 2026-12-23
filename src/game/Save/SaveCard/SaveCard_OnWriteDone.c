// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02006240 {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    u32 unk8;
    u8 unkC[0x201];
    u8 unk20D;
    u8 unk20E;
} UnkStruct_02006240;

u32 CARD_GetResultCode(void);
void CARD_UnlockBackup(u16 a);
void OS_GetTick(void);

void SaveCard_OnWriteDone(UnkStruct_02006240 *self) {
    u32 r;
    self->unk20D = 0;
    r = CARD_GetResultCode();
    CARD_UnlockBackup(self->unk4);
    if (r != 0) {
        self->unk20E = 1;
        self->unk8 = r;
    }
    OS_GetTick();
}

#pragma thumb reset

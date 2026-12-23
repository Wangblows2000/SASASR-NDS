#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02114fcc {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} UnkStruct_02114fcc;

typedef struct UnkStruct_020392a0 {
    u8 unk0[0x14];
    u8 unk14;
    u8 unk15[3];
    s32 unk18;
    s64 tick;       /* 0x1c */
    u8 unk24[0x8];
    u32 polyCount;  /* 0x2c */
    u32 vtxCount;   /* 0x30 */
} UnkStruct_020392a0;

extern UnkStruct_02114fcc gDisplayState;
extern void *data_027e018c;
extern void NNS_G3dGeWaitSendDL(UnkStruct_020392a0 *self);
extern void OS_WaitVBlankIntr(void);
extern s64 OS_GetTick(void);
extern void NetManager_Update(void *p);

void Display_EndFrame(UnkStruct_020392a0 *self) {
    NNS_G3dGeWaitSendDL(self);
    if (gDisplayState.unk0 == 0) {
        self->polyCount = *(vu16 *)0x04000604;
        self->vtxCount = *(vu16 *)0x04000606;
        *(vu32 *)0x04000540 = 3;
        OS_WaitVBlankIntr();
        self->tick = OS_GetTick();
        NetManager_Update(data_027e018c);
        return;
    }
    if (self->unk14) {
        self->unk14 = 0;
        if (self->unk18 == 0) OS_WaitVBlankIntr();
        self->unk18 = -1;
    }
    self->polyCount = *(vu16 *)0x04000604;
    self->vtxCount = *(vu16 *)0x04000606;
    *(vu32 *)0x04000540 = 3;
    gDisplayState.unk2 = 1;
    OS_WaitVBlankIntr();
    self->tick = OS_GetTick();
    NetManager_Update(data_027e018c);
}

#pragma thumb reset

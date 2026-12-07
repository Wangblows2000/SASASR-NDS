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

extern UnkStruct_02114fcc data_02114fcc;
extern void *data_027e018c;
extern void func_020c6088(UnkStruct_020392a0 *self);
extern void func_020d8488(void);
extern s64 func_020d7dd8(void);
extern void func_02043074(void *p);

void func_020392a0(UnkStruct_020392a0 *self) {
    func_020c6088(self);
    if (data_02114fcc.unk0 == 0) {
        self->polyCount = *(vu16 *)0x04000604;
        self->vtxCount = *(vu16 *)0x04000606;
        *(vu32 *)0x04000540 = 3;
        func_020d8488();
        self->tick = func_020d7dd8();
        func_02043074(data_027e018c);
        return;
    }
    if (self->unk14) {
        self->unk14 = 0;
        if (self->unk18 == 0) func_020d8488();
        self->unk18 = -1;
    }
    self->polyCount = *(vu16 *)0x04000604;
    self->vtxCount = *(vu16 *)0x04000606;
    *(vu32 *)0x04000540 = 3;
    data_02114fcc.unk2 = 1;
    func_020d8488();
    self->tick = func_020d7dd8();
    func_02043074(data_027e018c);
}

#pragma thumb reset

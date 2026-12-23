// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02004f4c_Info {
    u32 unk0;
    s32 unk4;
} UnkStruct_02004f4c_Info;

typedef struct UnkStruct_02004f4c_Res {
    u8 unk0[0xc];
    UnkStruct_02004f4c_Info *unkC;
} UnkStruct_02004f4c_Res;

typedef struct UnkStruct_02004f4c_Sub {
    u32 unk0;
    UnkStruct_02004f4c_Res *unk4;
    u8 unk8[8];
    s32 unk10;
    u8 unk14[0x1c];
} UnkStruct_02004f4c_Sub;

typedef struct UnkStruct_02004f4c {
    u32 unk0;
    UnkStruct_02004f4c_Sub unk4;
    UnkStruct_02004f4c_Sub unk34;
    u8 unk64;
} UnkStruct_02004f4c;

void AnimPlayer_Play(UnkStruct_02004f4c *self, UnkStruct_02004f4c_Res *res, u32 a, u32 b, u32 c, u32 d);

BOOL AnimPlayer_PlayAtFrame(UnkStruct_02004f4c *self, UnkStruct_02004f4c_Res *res, u32 a, u32 b, u32 c, s32 pos, u32 d) {
    UnkStruct_02004f4c_Sub *sub = NULL;
    s32 lim;

    if (self->unk64 && self->unk34.unk4 == res) {
        sub = &self->unk34;
    } else if (!self->unk64 && self->unk4.unk4 == res) {
        sub = &self->unk4;
    } else {
        lim = (res->unkC->unk4 - 4) << 12;
        if (a == 0 && pos < lim) {
            AnimPlayer_Play(self, res, a, b, c, d);
            sub = &self->unk34;
        }
    }
    if (sub != NULL) {
        sub->unk10 = pos;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

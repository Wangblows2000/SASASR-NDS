#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020395b0_C {
    u32 unk0;
    s32 frames;
} UnkStruct_020395b0_C;

typedef struct UnkStruct_020395b0_B {
    u8 unk0[0xc];
    UnkStruct_020395b0_C *anm;
} UnkStruct_020395b0_B;

typedef struct UnkStruct_020395b0_A {
    s32 frame;
    UnkStruct_020395b0_B *res;
} UnkStruct_020395b0_A;

typedef struct UnkStruct_020395b0 {
    u8 unk0[0x10];
    void *unk10;
    u8 unk14[0x64];
    UnkStruct_020395b0_A *anm;
} UnkStruct_020395b0;

extern void AnimPlayer_Update(void *p);

void Model_UpdateAnims(UnkStruct_020395b0 *self) {
    UnkStruct_020395b0_A *a;
    if (self->unk10 != 0) AnimPlayer_Update(self->unk10);
    a = self->anm;
    if (a != 0) {
        s32 f = a->frame + 0x800;
        if (f >= a->res->anm->frames << 12) f = 0;
        a->frame = f;
    }
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020398ec_Ent {
    void *p;
    u32 unk4;
} UnkStruct_020398ec_Ent;

typedef struct UnkStruct_020398ec {
    void *vtbl;
    u8 unk4[0xc];
    void *unk10;
    UnkStruct_020398ec_Ent *ents;
    u8 unk18[0x4];
    s32 count;
} UnkStruct_020398ec;

extern u8 data_02107bd0[];
extern u8 data_0210320c[];
extern void *data_021145c4;
extern void *data_027e0188;
extern void func_02004b14(void *p);
extern void func_02038344(void *p);
extern void func_02038350(void *p);
extern void func_020051b0(void *ctx, void *p);
extern void func_02039bd8(void *ctx, void *p);

UnkStruct_020398ec *func_020398ec(UnkStruct_020398ec *self) {
    void *p;
    s32 i;
    self->vtbl = data_02107bd0;
    p = self->unk10;
    if (p != 0) {
        func_02004b14(p);
        func_02038344(p);
    }
    for (i = 0; i < self->count; i++) {
        if (self->ents[i].p != 0) func_020051b0(data_021145c4, self->ents[i].p);
    }
    func_02038350(self->ents);
    self->vtbl = data_0210320c;
    func_02039bd8(data_027e0188, self);
    func_02038344(self);
    return self;
}

#pragma thumb reset

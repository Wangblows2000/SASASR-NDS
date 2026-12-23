// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020071c4_Obj UnkStruct_020071c4_Obj;

typedef struct UnkStruct_020071c4_Vtbl {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
    void (*fn10)(UnkStruct_020071c4_Obj *self);
} UnkStruct_020071c4_Vtbl;

struct UnkStruct_020071c4_Obj {
    UnkStruct_020071c4_Vtbl *vtbl;
};

typedef struct UnkStruct_020071c4 {
    void *vtbl;
    u8 unk4[0xc];
    u8 unk10;
    u8 unk11[0xb];
    void *unk1C;
    void *unk20;
    u8 unk24[0x1c];
    s32 count;
    u32 unk44;
    UnkStruct_020071c4_Obj **objs;
} UnkStruct_020071c4;

extern u32 gRenderList;
void RenderList_Add(u32 a, void *b, u32 c);
void BgScreen_LoadVram(void *p, u32 mode);

void Hud_Enter(UnkStruct_020071c4 *self) {
    s32 i;

    RenderList_Add(gRenderList, self, 3);
    BgScreen_LoadVram(self->unk1C, 1);
    BgScreen_LoadVram(self->unk20, 0);
    for (i = 0; i < self->count; i++) {
        self->objs[i]->vtbl->fn10(self->objs[i]);
    }
    self->unk10 = 1;
}

#pragma thumb reset

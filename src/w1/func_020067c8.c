// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020067c8_Obj UnkStruct_020067c8_Obj;

typedef struct UnkStruct_020067c8_Vtbl {
    void *unk0;
    void *unk4;
    void *(*getData)(UnkStruct_020067c8_Obj *self);
    u32 (*getSize)(UnkStruct_020067c8_Obj *self);
    void *unk10;
    void (*onLoaded)(UnkStruct_020067c8_Obj *self);
} UnkStruct_020067c8_Vtbl;

struct UnkStruct_020067c8_Obj {
    UnkStruct_020067c8_Vtbl *vtbl;
};

typedef struct UnkStruct_020067c8 {
    u8 unk0[0xc];
    u8 unkC[0x201];
    u8 unk20D;
    u8 unk20E;
    u8 unk20F;
    u8 unk210[0x12c];
    UnkStruct_020067c8_Obj *unk33C;
    u32 *unk340;
} UnkStruct_020067c8;

extern u8 data_02114f5d;
u32 func_020d0c24(void *ctx, const void *data, u32 size);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020380d0(u32 heap, void *p);
void func_020d7dd8(void);

BOOL func_020067c8(UnkStruct_020067c8 *self) {
    u32 crc;
    u32 e;
    void *dst;

    if (self->unk20D) {
        return TRUE;
    }
    if (self->unk340 != NULL) {
        crc = *self->unk340;
        if (crc != func_020d0c24(self->unkC, self->unk340 + 1, self->unk33C->vtbl->getSize(self->unk33C))) {
            self->unk20F = 1;
        } else {
            e = func_020d83fc();
            dst = self->unk33C->vtbl->getData(self->unk33C);
            func_020d5208(self->unk340 + 1, dst, self->unk33C->vtbl->getSize(self->unk33C));
            self->unk33C->vtbl->onLoaded(self->unk33C);
            func_020d8410(e);
        }
        data_02114f5d = 1;
        func_020380d0(3, self->unk340);
        data_02114f5d = 0;
        self->unk340 = NULL;
        func_020d7dd8();
    }
    return FALSE;
}

#pragma thumb reset

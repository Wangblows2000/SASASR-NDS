#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02006a2c {
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    u32 unk8;
    fx32 unkC;
    fx32 unk10;
    fx32 unk14;
    fx32 unk18;
    u32 unk1C;
    s16 unk20;
    s16 unk22;
    u32 unk24;
} UnkStruct_02006a2c;

typedef struct UnkStruct_02006a2c_Glob {
    u32 unk0;
    fx32 m[4];
} UnkStruct_02006a2c_Glob;

typedef struct UnkStruct_02006a2c_Entry {
    u8 unk0[0x1c];
    u32 unk1C;
    u8 unk20[8];
} UnkStruct_02006a2c_Entry;

typedef struct UnkStruct_02006a2c_Ctx {
    s32 cur;
    u8 unk4[8];
    UnkStruct_02006a2c_Entry *entries;
} UnkStruct_02006a2c_Ctx;

extern UnkStruct_02006a2c_Glob data_02103188;
extern UnkStruct_02006a2c_Ctx *data_027e0094;
extern char data_0210319c[];
extern char data_021031b0[];
extern u8 data_021145e8;

void func_020d680c(char *dst, const char *fmt, u32 a, u32 b);
u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
u32 func_0203ef94(char *name, UnkStruct_Handle4 h, u32 a);

UnkStruct_02006a2c *func_02006a2c(UnkStruct_02006a2c *self, u32 a, u32 b, u32 w, u16 h, u32 c) {
    data_02103188.unk0 = b;
    {
        char buf[0x40] = {0};
        UnkStruct_Handle4 hash;
        u32 v = *(volatile u32 *)&data_027e0094->entries[data_027e0094->cur].unk1C;

        func_020d680c(buf, data_0210319c, a, v);
        hash.v = func_0203b000(&hash, data_021031b0);
        self->unk24 = func_0203ef94(buf, hash, 2);
    }
    self->w = w >> 1;
    self->h = (u32)h >> 1;
    self->x = self->w - 0x80;
    self->y = self->h - 0x60;
    self->unk20 = 0;
    self->unk1C = c;
    self->unk8 = c;
    self->unk22 = 0;
    self->unkC = 0x1000;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0x1000;
    data_02103188.m[0] = 0x1000;
    data_02103188.m[1] = 0;
    data_02103188.m[2] = 0;
    data_02103188.m[3] = 0x1000;
    data_021145e8 = 0;
    return self;
}

#pragma thumb reset

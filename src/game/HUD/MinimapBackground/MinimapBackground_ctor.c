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

extern UnkStruct_02006a2c_Glob sMinimapBgLayer;
extern UnkStruct_02006a2c_Ctx *gTrackTable;
extern char data_0210319c[];
extern char data_021031b0[];
extern u8 sMinimapBgScroll;

void OS_SPrintf(char *dst, const char *fmt, u32 a, u32 b);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
u32 BgScreen_Load(char *name, UnkStruct_Handle4 h, u32 a);

UnkStruct_02006a2c *MinimapBackground_ctor(UnkStruct_02006a2c *self, u32 a, u32 b, u32 w, u16 h, u32 c) {
    sMinimapBgLayer.unk0 = b;
    {
        char buf[0x40] = {0};
        UnkStruct_Handle4 hash;
        u32 v = *(volatile u32 *)&gTrackTable->entries[gTrackTable->cur].unk1C;

        OS_SPrintf(buf, data_0210319c, a, v);
        hash.v = NameHash_FromString(&hash, data_021031b0);
        self->unk24 = BgScreen_Load(buf, hash, 2);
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
    sMinimapBgLayer.m[0] = 0x1000;
    sMinimapBgLayer.m[1] = 0;
    sMinimapBgLayer.m[2] = 0;
    sMinimapBgLayer.m[3] = 0x1000;
    sMinimapBgScroll = 0;
    return self;
}

#pragma thumb reset

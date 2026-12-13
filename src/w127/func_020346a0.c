#include <nitro/types.h>

typedef struct {
    u8 pad0[0x5c];
    s32 f5c;
    fx32 f60;
    s32 f64;
    s32 f68;
    fx32 f6c;
    s32 f70;
    u8 pad74[0xfc - 0x74];
    s32 ffc;
    s32 f100;
    fx32 f104;
    s32 f108;
    u8 pad10c[4];
    s32 f110;
    u8 pad114[0x11c - 0x114];
    u8 f11c;
    u8 pad11d[3];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12c[0x138 - 0x12c];
    s32 f138;
    s32 f13c;
    s32 f140;
    s32 f144;
    s32 f148;
    u8 pad14c[4];
    u8 f150;
    u8 f151;
    u8 f152;
} UnkStruct_020346a0;

extern u8 *data_027e0064;

void func_0200ef1c(UnkStruct_020346a0 *);

#pragma thumb on
BOOL func_020346a0(UnkStruct_020346a0 *o)
{
    func_0200ef1c(o);
    if (data_027e0064[0xbca] == 0) {
        return FALSE;
    }
    o->f68 = 1;
    o->f6c = 0x32000;
    o->f70 = 2;
    o->f60 = -0x1000;
    o->f5c = 0;
    o->f64 = 0;
    o->f150 = 0;
    o->f151 = 0;
    o->f138 = 4;
    o->f140 = 0;
    o->f144 = 0;
    o->f148 = 0;
    o->f13c = 0x16;
    o->ffc = 0;
    o->f100 = 0;
    o->f104 = 0x1000;
    o->f108 = 0;
    o->f110 = 0;
    o->f11c = 0;
    o->f120 = 0;
    o->f124 = -1;
    o->f128 = 0;
    o->f152 = 0;
    return TRUE;
}
#pragma thumb reset

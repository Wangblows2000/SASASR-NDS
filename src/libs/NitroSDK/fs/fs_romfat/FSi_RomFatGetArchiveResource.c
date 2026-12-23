#include <nitro/types.h>

#pragma thumb on

u8 *CARD_GetRomHeader(void);

typedef struct {
    u32 unk0;
    u32 unk4;
    s64 unk8;
    s64 unk10;
    s64 unk18;
    s64 unk20;
    s64 unk28;
} UnkStruct_020cc230;

s32 FSi_RomFatGetArchiveResource(void *p, UnkStruct_020cc230 *o) {
    u8 *x = CARD_GetRomHeader();
    o->unk20 = 0;
    o->unk28 = 0;
    o->unk0 = *(u32 *)(x + 0x80);
    o->unk4 = 0;
    o->unk8 = 0;
    o->unk10 = 0x7fffffff;
    o->unk18 = 0x7fffffff;
    return 0;
}

#pragma thumb reset

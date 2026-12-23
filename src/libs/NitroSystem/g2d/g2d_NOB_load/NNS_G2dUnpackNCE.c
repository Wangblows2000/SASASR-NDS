#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020c122c_E {
    u32 unk0;
    u32 unk4;
} UnkStruct_020c122c_E;

typedef struct UnkStruct_020c122c {
    u16 n;
    u16 pad;
    u32 unk4;
    u32 unk8;
    UnkStruct_020c122c_E *unkc;
    u32 unk10;
    u32 unk14;
} UnkStruct_020c122c;

u32 GetPtrOamArrayHead_(UnkStruct_020c122c *s);
UnkStruct_020c122c_E *NNS_G2dGetCellDataByIdx(UnkStruct_020c122c *s, u32 idx);
void UnPackExtendedData_(u32 p);

static inline UnkStruct_020c122c_E *Unpack(UnkStruct_020c122c_E *p) {
    p->unk4 += (u32)p;
    return p;
}

void NNS_G2dUnpackNCE(UnkStruct_020c122c *s) {
    u32 base;
    u16 i;
    s->unk4 += (u32)s;
    base = GetPtrOamArrayHead_(s);
    for (i = 0; i < s->n; i++) {
        UnkStruct_020c122c_E *e = NNS_G2dGetCellDataByIdx(s, i);
        e->unk4 += base;
    }
    if (s->unkc != 0) {
        s->unkc = (UnkStruct_020c122c_E *)((u32)s->unkc + (u32)s);
        s->unkc = Unpack(s->unkc);
    }
    if (s->unk14 != 0) {
        s->unk14 += (u32)s;
        UnPackExtendedData_(s->unk14);
    }
}

#pragma thumb reset

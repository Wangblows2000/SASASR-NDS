// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_020394b4_V {
    s32 x, y, z;
};

typedef struct UnkStruct_020394b4_Res {
    u8 unk0[0x8];
    s32 refs;
    u8 unkC[0x20];
    s32 unk2C;
    UnkStruct_020394b4_V unk30;
} UnkStruct_020394b4_Res;

typedef struct UnkStruct_020394b4_Ent {
    UnkStruct_020394b4_Res *p;
    u32 unk4;
} UnkStruct_020394b4_Ent;

typedef struct UnkStruct_020394b4 {
    void *vtbl;
    u8 unk4;
    u8 pad5[3];
    s32 unk8;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u32 unk10;
    UnkStruct_020394b4_Ent *ents;
    u32 unk18;
    s32 count;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    s32 unk30;
    UnkStruct_020394b4_V unk34;
    u8 unk40;
    u8 unk41;
    u8 pad42[2];
    s32 unk44;
    u8 pad48[4];
    u16 unk4C;
    u16 unk4E;
    UnkStruct_020394b4_V unk50;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[8];
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
} UnkStruct_020394b4;

extern "C" {
extern u8 data_02107bd0[];
extern void *func_02038338(u32 size);
}

static inline void CopyV(s32 *d, s32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

extern "C" UnkStruct_020394b4 *func_020394b4(UnkStruct_020394b4 *self, UnkStruct_020394b4_Res **res, s32 n) {
    UnkStruct_020394b4_V v;
    s32 i;

    self->unk4 = 1;
    self->unk8 = -1;
    self->unkC = -1;
    self->unkE = 0;
    self->unkF = 1;
    self->unk10 = 0;
    /* derived vtable replaces the base one here */
    self->vtbl = data_02107bd0;
    self->unk18 = 0;
    self->count = n;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk2C = 0;
    self->unk2D = 1;
    self->unk2E = 0;
    self->unk2F = 1;
    self->unk40 = 1;
    self->unk41 = 0;
    self->unk44 = 0x1000;
    self->unk4C = 0;
    self->unk4E = 0;
    v.x = 0xfff;
    v.y = 0;
    v.z = 0;
    CopyV((s32 *)&self->unk50, (s32 *)&v);
    self->unk5C = 0;
    self->unk60 = 0;
    self->unk64 = 0;
    self->unk68 = 0;
    self->unk74 = 0;
    self->unk78 = 0;
    self->unk7C = 0;
    self->unk80 = 0;
    self->unk84 = -1;
    self->ents = (UnkStruct_020394b4_Ent *)func_02038338(n * 8);
    for (i = 0; i < self->count; i++) {
        self->ents[i].p = res[i];
        self->ents[i].p->refs++;
        self->ents[i].unk4 = 0;
    }
    self->unk34 = self->ents[0].p->unk30;
    self->unk30 = self->ents[0].p->unk2C;
    self->unkE = 1;
    return self;
}

#pragma thumb reset

// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0200afb0_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 n);
    u8 unk4[0xc];
    fx32 x;
    fx32 y;
};

struct UnkStruct_0200afb0 {
    u8 unk0[7];
    u8 unk7;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u8 unk14[4];
    fx32 unk18;
    fx32 unk1C;
    fx32 unk20;
    u8 unk24[4];
    UnkStruct_0200afb0_Obj *obj28;
    UnkStruct_0200afb0_Obj *obj2C;
    UnkStruct_0200afb0_Obj *obj30;
};

struct UnkStruct_0200afb0_Arg {
    u8 unk0[0xacc];
    u8 unkACC;
    u8 unkACD[0x8b];
    u32 unkB58;
};

struct UnkStruct_0200afb0_Glob {
    u8 unk0[0x774];
    u32 unk774;
    s32 mode;
};

struct UnkStruct_0200afb0_Cfg {
    u8 unk0[0xa];
    u8 unkA;
};

extern "C" {
extern UnkStruct_0200afb0_Glob *gRace;
extern UnkStruct_0200afb0_Cfg kPositionCounterGlyphWidths;
s32 Race_CountNotEliminated(UnkStruct_0200afb0_Glob *g);
void Sprite_SetCell(UnkStruct_0200afb0_Obj *obj, u32 n);
}

static inline void SetPos_0200afb0(UnkStruct_0200afb0_Obj *o, fx32 x, fx32 y) {
    o->x = x;
    o->y = y;
}

extern "C" void HudPositionCounter_Update(UnkStruct_0200afb0 *s, UnkStruct_0200afb0_Arg *p) {
    fx32 x;
    s32 mode;
    UnkStruct_0200afb0_Glob *g;
    s->unk8 = p->unkB58;
    g = gRace;
    mode = g->mode;
    if (mode == 13 || mode == 14 || mode == 3 || mode == 10) {
        if (p->unkACC != 0) {
            s->unkC = s->unk10;
        } else {
            u32 v = Race_CountNotEliminated(g);
            s->unkC = v;
            s->unk10 = v;
        }
    } else {
        s->unkC = g->unk774;
    }
    if (s->unkC != 0 && s->unk8 > s->unkC) {
        s->unk8 = s->unkC;
    }
    if (s->unk8 > 6) {
        s->unk8 = 6;
    }
    if (s->unk7 != 0) {
        s->obj28->f6(s->unk8);
        Sprite_SetCell(s->obj28, s->unk8);
        s->obj30->f6(s->unkC);
        Sprite_SetCell(s->obj30, s->unkC);
        SetPos_0200afb0(s->obj28, s->unk1C, s->unk18 - 0xa000);
        x = s->unk20;
        SetPos_0200afb0(s->obj2C, x, s->unk18);
        x += kPositionCounterGlyphWidths.unkA << 12;
        SetPos_0200afb0(s->obj30, x, s->unk18);
    }
}

#pragma thumb reset

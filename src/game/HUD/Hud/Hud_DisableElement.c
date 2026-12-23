// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_020079b8 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    u16 mask;
    u8 flag;
};

struct UnkStruct_020079b8 {
    u8 pad[0x36];
    u16 mask;
    u8 state[2];
    u16 counter[2];
    u8 pad3e[0x40 - 0x3e];
    s32 count;
    u32 pad44;
    UnkObj_020079b8 **items;
};

extern "C" {
}

#pragma thumb on
extern "C" void Hud_DisableElement(UnkStruct_020079b8 *s, s32 bit) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkObj_020079b8 *o = s->items[i];
        if ((1 << bit) == o->mask) {
            if (s->state[o->flag ? 1 : 0]) {
                o->f9();
            }
            s->mask &= (u16)~(1 << bit);
            return;
        }
    }
}
#pragma thumb reset

// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_02007960 {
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

struct UnkStruct_02007960 {
    u8 pad[0x36];
    u16 mask;
    u8 state[2];
    vu16 counter[2];
    u8 pad3e[0x40 - 0x3e];
    s32 count;
    u32 pad44;
    UnkObj_02007960 **items;
};

extern "C" {
void ObjVram_unk_0203f56c(void);
void BgVram_unk_0203dd70(void);
}

#pragma thumb on
extern "C" void Hud_HideScreen(UnkStruct_02007960 *s, s32 idx) {
    vu16 *cnt = &s->counter[idx];
    (*cnt)++;
    if (*cnt == 1) {
        s32 i;
        for (i = 0; i < s->count; i++) {
            UnkObj_02007960 *o = s->items[i];
            if ((s->mask & o->mask) && idx == (o->flag ? 1 : 0)) {
                o->f9();
            }
        }
        s->state[idx] = 0;
    }
}
#pragma thumb reset

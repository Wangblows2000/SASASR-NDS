// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200a308 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a308 {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    UnkObj_0200a308 *f14;
    UnkObj_0200a308 *arr[10];
};

#pragma thumb on
extern "C" void HudAimStars_Show(UnkStruct_0200a308 *s) {
    s32 i;
    if (!s->f7) {
        if (s->f14 != NULL) {
            s->f14->f2();
        }
        for (i = 0; i < 10; i++) {
            s->arr[i]->f2();
        }
        s->f7 = 1;
    }
}
#pragma thumb reset

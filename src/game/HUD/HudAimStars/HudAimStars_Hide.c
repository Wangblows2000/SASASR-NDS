// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200a338 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a338 {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    UnkObj_0200a338 *f14;
    UnkObj_0200a338 *arr[10];
};

#pragma thumb on
extern "C" void HudAimStars_Hide(UnkStruct_0200a338 *s) {
    s32 i;
    if (s->f7) {
        if (s->f14 != NULL) {
            s->f14->f3();
        }
        for (i = 0; i < 10; i++) {
            s->arr[i]->f3();
        }
        s->f7 = 0;
    }
}
#pragma thumb reset

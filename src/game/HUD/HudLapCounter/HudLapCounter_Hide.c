// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200add4 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200add4 {
    u8 pad[8];
    u8 f8;
    u8 pad9[0x24 - 9];
    UnkObj_0200add4 *f24;
    UnkObj_0200add4 *objs[3];
};

#pragma thumb on
extern "C" void HudLapCounter_Hide(UnkStruct_0200add4 *s) {
    s32 i;
    if (s->f8) {
        if (s->f24 != NULL) {
            s->f24->f3();
        }
        for (i = 0; i < 3; i++) {
            s->objs[i]->f3();
        }
        s->f8 = 0;
    }
}
#pragma thumb reset

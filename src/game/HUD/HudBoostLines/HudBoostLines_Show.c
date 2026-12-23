// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200a934 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a934 {
    u8 pad[7];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    UnkObj_0200a934 *objs[4];
};

#pragma thumb on
extern "C" void HudBoostLines_Show(UnkStruct_0200a934 *s) {
    s32 i;
    if (s->f8) {
        for (i = 0; i < 4; i++) {
            if (s->objs[i] != NULL) {
                s->objs[i]->f2();
            }
        }
        s->f7 = 1;
    }
}
#pragma thumb reset

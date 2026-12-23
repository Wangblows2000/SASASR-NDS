// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_02009504 {
    virtual void f0();
    virtual void f1();
    virtual void f2(s32 a);
};

struct UnkStruct_02009504 {
    u8 pad[0x1c];
    UnkObj_02009504 *f1c;
    UnkObj_02009504 *f20;
    UnkObj_02009504 *f24;
};

#pragma thumb on
extern "C" void HudBattlePanel_Update(UnkStruct_02009504 *s, s32 a) {
    if (s->f1c != NULL) {
        s->f1c->f2(a);
    }
    if (s->f24 != NULL) {
        s->f24->f2(a);
    }
    s->f20->f2(a);
}
#pragma thumb reset

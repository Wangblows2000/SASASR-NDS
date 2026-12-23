// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200a6dc {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

#pragma thumb on
extern "C" void HudBattleHealth_ShowSprites(void *self, UnkObj_0200a6dc **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            arr[i]->f2();
        }
    }
}
#pragma thumb reset

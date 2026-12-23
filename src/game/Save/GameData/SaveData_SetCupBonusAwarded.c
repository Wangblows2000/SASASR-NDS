// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02013e14 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02013e14 {
    u8 pad0[8];
    Sub_02013e14 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

extern "C" {
extern G_02013e14 *gGameData;
void SaveData_SetCupBonusAwarded(u8 *o, s32 i, BOOL on);
}

#pragma thumb on

void SaveData_SetCupBonusAwarded(u8 *o, s32 i, BOOL on)
{
    if (i < 6) {
        if (on) {
            o[i] |= 2;
        } else {
            o[i] &= ~2;
        }
        if (gGameData->f1410 == 0) {
            gGameData->f8->Refresh();
        }
    }
}

#pragma thumb reset

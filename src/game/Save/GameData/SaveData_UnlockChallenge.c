// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0211498c-0x02114994
#include <nitro/types.h>
#include <w75/unlock.h>

extern "C" {
u8 sNewChallenges[8] = {0};
}

extern "C" void SaveData_UnlockChallenge(W75Save *o, s32 i);

#pragma thumb on

void SaveData_UnlockChallenge(W75Save *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_IsSet(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        if (W75_Count(o) == 49) {
            W75_Unlock1(o, 47);
        }
    }
}

#pragma thumb reset

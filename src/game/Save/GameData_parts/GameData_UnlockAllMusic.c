// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Save/GameData.h"
#include "game/Race/GameMode.h"

struct Sub_02016268 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Refresh();
};

struct G_02016268_GameData_UnlockAllMusic {
    u8 pad0[8];
    Sub_02016268 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

static inline void Dirty_02016268(void)
{
    if (!(*(G_02016268_GameData_UnlockAllMusic * *)&gGameData)->f1410) {
        (*(G_02016268_GameData_UnlockAllMusic * *)&gGameData)->f8->Refresh();
    }
}

static inline void SetBit_02016268(u8 *bits, s32 i)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

#pragma thumb on
#pragma opt_propagation off

void GameData_UnlockAllMusic(GameData *p)
{
    s32 i = 0;
    do {
        if (i < 0x18) {
            u8 *bits = p->saveData.ownedMusic;
            SetBit_02016268(bits, i);
        }
        Dirty_02016268();
        SaveData_CheckShopChallenges(&p->saveData);
        i++;
    } while (i < 0x18);
}

#pragma opt_propagation reset
#pragma thumb reset

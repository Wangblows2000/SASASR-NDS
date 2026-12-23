// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_020161d4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Refresh();
};

struct G_020161d4 {
    u8 pad0[8];
    Sub_020161d4 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

struct Save_020161d4 {
    u8 f0[6];
    u8 ranks[0x37];
    u8 bits[7];
    u8 a[3];
    u8 b[3];
    u8 c[3];
};

struct Obj_020161d4 {
    u8 pad0[0x174];
    Save_020161d4 save;
};

extern "C" {
extern G_020161d4 *gGameData;
void SaveData_CheckShopChallenges(Save_020161d4 *o);
void GameData_UnlockAllTracks(Obj_020161d4 *p);
}

static inline void Dirty_020161d4(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
}

static inline void SetBit_020161d4(u8 *bits, s32 i)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

#pragma thumb on
#pragma opt_propagation off

void GameData_UnlockAllTracks(Obj_020161d4 *p)
{
    s32 i = 0;
    do {
        if (i < 0x18) {
            u8 *bits = p->save.b;
            SetBit_020161d4(bits, i);
        }
        Dirty_020161d4();
        SaveData_CheckShopChallenges(&p->save);
        i++;
    } while (i < 0x18);
}

#pragma opt_propagation reset
#pragma thumb reset

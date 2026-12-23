// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct Sub_t { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Refresh(); };
struct G_t { u8 pad0[8]; Sub_t *f8; u8 padc[0x1410 - 0xc]; u8 f1410; };
struct Save_t { u8 f0[6]; u8 ranks[0x37]; u8 bits[7]; u8 a[3]; u8 b[3]; u8 c[3]; };
struct Obj_t { u8 pad0[0x174]; Save_t save; };
extern "C" {
extern G_t *gGameData;
void SaveData_CheckShopChallenges(Save_t *o);
void GameData_UnlockEverything(Obj_t *p);
}
static inline void Dirty(void) { if (!gGameData->f1410) { gGameData->f8->Refresh(); } }
static inline void SetBit(u8 *bits, s32 i) { bits[(u32)i >> 3] |= (u8)(1 << (i & 7)); }
#pragma thumb on
void GameData_UnlockEverything(Obj_t *p)
{
    u8 *a;
    s32 i;

    a = p->save.a;
    for (i = 0; i <= 20; i++) {
        if (i < 20) SetBit(a, i);
        Dirty();
        SaveData_CheckShopChallenges(&p->save);
    }
    a = p->save.b;
    for (i = 0; i < 24; i++) {
        if (i < 24) SetBit(a, i);
        Dirty();
        SaveData_CheckShopChallenges(&p->save);
    }
    a = p->save.c;
    for (i = 0; i < 24; i++) {
        if (i < 24) SetBit(a, i);
        Dirty();
        SaveData_CheckShopChallenges(&p->save);
    }
    for (i = 0; i < 0x37; i++) {
        if (i < 0x37) p->save.ranks[i] |= 1;
        Dirty();
    }
    for (i = 0; i <= 6; i++) {
        if (i < 6) p->save.f0[i] |= 1;
        Dirty();
    }
}
#pragma thumb reset

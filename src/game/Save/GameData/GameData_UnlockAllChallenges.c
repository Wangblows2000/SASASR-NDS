// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#pragma always_inline on
#include <nitro/types.h>
#include <w75/unlock.h>

/* completes the header's u8[]: with a known size, stores through it alias the save bits */
extern "C" u8 sNewChallenges[8];

/* sNewChallenges seen through a second declaration: the first-level inline has its
 * own literal-pool word for it, separate from the one the deeper levels share. (The original
 * file defined this global; src/w75/SaveData_UnlockChallenge.c owns the definition here.) */
namespace UnkNs_02016320 {
extern "C" u8 sNewChallenges[8];
}

struct UnkStruct_02016320 {
    u8 pad0[0x174];
    W75Save save;
};

struct UnkBits_02016320 {
    u8 b[7];
    inline void Set(s32 i) { b[(u32)i >> 3] |= (u8)(1 << (i & 7)); }
};

extern "C" void GameData_UnlockAllChallenges(UnkStruct_02016320 *o);

static inline void SetData_02016320(s32 i)
{
    if (i < 50) {
        UnkNs_02016320::sNewChallenges[(u32)i >> 3] |= (u8)(0x80 >> (i & 7));
    }
}

static inline void Unlock_02016320(W75Save *o, s32 i)
{
    if (gGameData->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_IsSet(o, i)) {
        SetData_02016320(i);
        ((UnkBits_02016320 *)o->bits)->Set(i);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_UnlockX1(o, 47);
        }
    }
}

#pragma thumb on

void GameData_UnlockAllChallenges(UnkStruct_02016320 *o)
{
    u32 i;

    for (i = 0; i < 50; i++) {
        Unlock_02016320(&o->save, i);
    }
}

#pragma thumb reset

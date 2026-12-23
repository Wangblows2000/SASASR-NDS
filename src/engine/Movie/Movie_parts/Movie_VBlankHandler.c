// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_021151f0_0203d1bc UnkStruct_021151f0_0203d1bc;

struct UnkStruct_021151f0_0203d1bc {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
};

#pragma thumb on
#pragma opt_propagation off

struct UnkObj_0203d1bc {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
};

extern "C" {
extern UnkObj_0203d1bc *gScreenFade;
extern UnkStruct_021151f0_0203d1bc sMovie;

void ScreenFade_ApplyBlend(UnkObj_0203d1bc *);
void GX_SetGraphicsMode(int, int, int);

static inline void Sw(int a, int b) {
    if (sMovie.fc == 0) {
        sMovie.fc = 1;
        GX_SetGraphicsMode(sMovie.f10 == 0 ? 6 : 2, a, b);
        sMovie.f10 ^= 1;
    }
}

void Movie_VBlankHandler(void) {
    gScreenFade->v2(1, 0);
    ScreenFade_ApplyBlend(gScreenFade);
#ifndef PLATFORM_DC /* there the player shows the pictures */
    { int z = 0; Sw(z, z); }
#endif
    *(u32 *)DSSHARED(0x02fffff8) = *(u32 *)DSSHARED(0x02fffff8) | 1;
}
}

#pragma thumb reset

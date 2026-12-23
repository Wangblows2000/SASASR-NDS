// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>

extern "C" s32 UiObjectRegistry_PlayAnim(W20Map *m, u32 key, s32 a, s32 b, s32 c, u8 d, s32 e, u8 f) {
    W20MapVOwner *o = W20Map_Find(m, key);
    if (o != 0) {
        return o->v05(a, b, c, d, e, f);
    }
    return 0;
}

#pragma thumb reset

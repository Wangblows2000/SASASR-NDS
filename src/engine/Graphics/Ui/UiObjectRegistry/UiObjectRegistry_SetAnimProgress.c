// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>

extern "C" s32 UiObjectRegistry_SetAnimProgress(W20Map *m, u32 key, s32 a, s32 b, s32 c) {
    W20MapVOwner *o = W20Map_Find(m, key);
    if (o != 0) {
        return o->v07(a, b, c);
    }
    return 0;
}

#pragma thumb reset

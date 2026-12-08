// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *func_02064f04(void *, const u32 *);
extern "C" s32 func_020647e8(W20Scene *, s32);

extern "C" s32 func_02064ca4(void *p, u32 key, s32 a) {
    W20Scene *s = func_02064f04(p, &key);
    if (s != 0) {
        return func_020647e8(s, a);
    }
    return 0;
}

#pragma thumb reset

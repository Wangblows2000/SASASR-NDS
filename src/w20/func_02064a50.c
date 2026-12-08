// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *func_02064f04(void *, const u32 *);
extern "C" void func_020646f0(W20Scene *, s32, s32);

extern "C" void func_02064a50(void *p, u32 key, s32 a, s32 b) {
    W20Scene *s = func_02064f04(p, &key);
    if (s != 0) {
        func_020646f0(s, a, b);
    }
}

#pragma thumb reset

// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *func_02064f04(void *, const u32 *);
extern "C" void *func_02063c34(W20Registry *, u32);
extern "C" s32 func_020665b8(void *, s32, u32);

extern "C" s32 func_02064c38(void *p, u32 key, s32 a, u32 key2) {
    void *o = func_02063c34(&data_02118bec, key);
    W20Scene *s = func_02064f04(p, &key2);
    if (s != 0 && o != 0) {
        return func_020665b8(o, a, s->f30);
    }
    return 0;
}

#pragma thumb reset

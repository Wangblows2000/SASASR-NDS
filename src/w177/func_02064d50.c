// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *func_02064f04(void *, const u32 *);
extern "C" BOOL func_020647f8(W20Scene *);

extern "C" BOOL func_02064d50(void *p, u32 key) {
    W20Scene *s = func_02064f04(p, &key);
    if (s != 0) {
        return func_020647f8(s);
    }
    return FALSE;
}

#pragma thumb reset

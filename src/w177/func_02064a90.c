// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>
#include <w20/scene.h>

extern "C" s32 func_02063f2c(W20Registry *m, u32 key, s32 a, s32 b);

extern "C" s32 func_02064a90(void *p, u32 key, s32 a, s32 b) {
    return func_02063f2c(&data_02118bec, key, a, b);
}

#pragma thumb reset

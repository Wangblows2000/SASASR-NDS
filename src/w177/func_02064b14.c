// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>
#include <w20/scene.h>

extern "C" s32 func_020640b8(W20Registry *m, u32 key, s32 a, s32 b, s32 c);

extern "C" s32 func_02064b14(void *p, u32 key, s32 a, s32 b, s32 c) {
    return func_020640b8(&data_02118bec, key, a, b, c);
}

#pragma thumb reset

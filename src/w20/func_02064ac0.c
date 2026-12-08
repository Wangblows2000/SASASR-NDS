// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" s32 func_02063f54(W20Registry *, u32, s32, s32, s32, u8, s32, u8);

extern "C" s32 func_02064ac0(void *p, u32 key, s32 a, s32 b, u8 c, u8 d) {
    return func_02063f54(&data_02118bec, key, a, b, b, c, 1, d);
}

#pragma thumb reset

// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
extern "C" u32 func_020d83fc(void);
extern "C" void func_020d8410(u32 old);
extern "C" void func_020380d0(u32 a, u32 b);
extern u32 data_0211948c[];
extern u32 data_021194a8[];
#pragma thumb on
extern "C" void func_020679a4(void) {
    if (data_0211948c[2] != 0) {
        u32 old = func_020d83fc();
        while (data_0211948c[2] != 0) {
            func_020380d0(2, data_021194a8[--data_0211948c[2]]);
        }
        func_020d8410(old);
    }
}
#pragma thumb reset

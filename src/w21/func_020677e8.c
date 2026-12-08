// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
} UnkEnt_func_020677e8;
extern "C" u32 func_020d83fc(void);
extern "C" void func_020d8410(u32 old);
extern u32 data_0211948c[];
extern UnkEnt_func_020677e8 data_0211a2a8[];
#pragma thumb on
extern "C" BOOL func_020677e8(u32 key) {
    u32 old = func_020d83fc();
    BOOL found = FALSE;
    u32 i;
    for (i = 0; i < data_0211948c[0] && !found; i++) {
        if (key == data_0211a2a8[i].f10) {
            found = TRUE;
        }
    }
    func_020d8410(old);
    return found;
}
#pragma thumb reset

// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct { u32 v; u8 pad4[0x14]; } UnkSlotW_func_02067600;
typedef struct { u8 v; u8 pad1[0x17]; } UnkSlotB_func_02067600;
extern "C" void func_020d752c(u32 a, u32 b);
extern "C" u32 func_020d83fc(void);
extern "C" void func_020d8410(u32 old);
extern u32 data_0211948c[];
extern UnkSlotW_func_02067600 data_0211a2a8[];
extern UnkSlotW_func_02067600 data_0211a2ac[];
extern UnkSlotW_func_02067600 data_0211a2b4[];
extern UnkSlotW_func_02067600 data_0211a2b0[];
extern UnkSlotW_func_02067600 data_0211a2b8[];
extern UnkSlotB_func_02067600 data_0211a2bc[];
#pragma thumb on
extern "C" void func_02067600(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4) {
    u32 old;
    func_020d752c(a0, a2);
    old = func_020d83fc();
    
    data_0211a2a8[data_0211948c[0]].v = a0;
    data_0211a2ac[data_0211948c[0]].v = a0;
    data_0211a2b4[data_0211948c[0]].v = a2;
    data_0211a2b0[data_0211948c[0]].v = a1;
    data_0211a2b8[data_0211948c[0]].v = a3;
    data_0211a2bc[data_0211948c[0]].v = a4;
    data_0211948c[0]++;
    func_020d8410(old);
}
#pragma thumb reset

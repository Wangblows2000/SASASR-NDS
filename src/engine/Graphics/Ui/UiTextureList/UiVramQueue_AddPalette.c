// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct { u32 v; u8 pad4[0x14]; } UnkSlotW_func_02067600;
typedef struct { u8 v; u8 pad1[0x17]; } UnkSlotB_func_02067600;
extern "C" void DC_FlushRange(u32 a, u32 b);
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32 old);
extern u32 sUiVramQueue[];
extern UnkSlotW_func_02067600 sUiVramQueue_palettes[];
extern UnkSlotW_func_02067600 data_0211a2ac[];
extern UnkSlotW_func_02067600 data_0211a2b4[];
extern UnkSlotW_func_02067600 data_0211a2b0[];
extern UnkSlotW_func_02067600 data_0211a2b8[];
extern UnkSlotB_func_02067600 data_0211a2bc[];
#pragma thumb on
extern "C" void UiVramQueue_AddPalette(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4) {
    u32 old;
    DC_FlushRange(a0, a2);
    old = OS_DisableInterrupts();
    
    sUiVramQueue_palettes[sUiVramQueue[0]].v = a0;
    data_0211a2ac[sUiVramQueue[0]].v = a0;
    data_0211a2b4[sUiVramQueue[0]].v = a2;
    data_0211a2b0[sUiVramQueue[0]].v = a1;
    data_0211a2b8[sUiVramQueue[0]].v = a3;
    data_0211a2bc[sUiVramQueue[0]].v = a4;
    sUiVramQueue[0]++;
    OS_RestoreInterrupts(old);
}
#pragma thumb reset

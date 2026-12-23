// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct UnkSlotB_func_02067660 UnkSlotB_func_02067660;
typedef struct UnkSlotW_func_02067660 UnkSlotW_func_02067660;

struct UnkSlotW_func_02067660 { u32 v; u8 pad4[0x14]; };

struct UnkSlotB_func_02067660 { u8 v; u8 pad1[0x17]; };

extern "C" void DC_FlushRange(u32 a, u32 b);
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32 old);
extern u32 sUiVramQueue[];
extern UnkSlotW_func_02067660 sUiVramQueue_textures[];
extern UnkSlotW_func_02067660 data_021196ac[];
extern UnkSlotW_func_02067660 data_021196b4[];
extern UnkSlotW_func_02067660 data_021196b0[];
extern UnkSlotW_func_02067660 data_021196b8[];
extern UnkSlotB_func_02067660 data_021196bc[];
#pragma thumb on
extern "C" void UiVramQueue_AddTexture(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4) {
    u32 old;
    DC_FlushRange(a0, a2);
    old = OS_DisableInterrupts();
    
    sUiVramQueue_textures[sUiVramQueue[3]].v = a0;
    data_021196ac[sUiVramQueue[3]].v = a0;
    data_021196b4[sUiVramQueue[3]].v = a2;
    data_021196b0[sUiVramQueue[3]].v = a1;
    data_021196b8[sUiVramQueue[3]].v = a3;
    data_021196bc[sUiVramQueue[3]].v = a4;
    sUiVramQueue[3]++;
    OS_RestoreInterrupts(old);
}
#pragma thumb reset

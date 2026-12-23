// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32 old);
extern "C" void Heap_Free(u32 a, u32 b);
extern u32 sUiVramQueue[];
extern u32 sUiVramQueue_freeBuffers[];
#pragma thumb on
extern "C" void UiVramQueue_FreeBuffers(void) {
    if (sUiVramQueue[2] != 0) {
        u32 old = OS_DisableInterrupts();
        while (sUiVramQueue[2] != 0) {
            Heap_Free(2, sUiVramQueue_freeBuffers[--sUiVramQueue[2]]);
        }
        OS_RestoreInterrupts(old);
    }
}
#pragma thumb reset

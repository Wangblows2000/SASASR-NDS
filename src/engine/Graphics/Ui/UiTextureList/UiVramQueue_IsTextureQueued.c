// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
} UnkEnt_func_020677a4;
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32 old);
extern u32 sUiVramQueue[];
extern UnkEnt_func_020677a4 sUiVramQueue_textures[];
#pragma thumb on
extern "C" BOOL UiVramQueue_IsTextureQueued(u32 key) {
    u32 old = OS_DisableInterrupts();
    BOOL found = FALSE;
    u32 i;
    for (i = 0; i < sUiVramQueue[3] && !found; i++) {
        if (key == sUiVramQueue_textures[i].f10) {
            found = TRUE;
        }
    }
    OS_RestoreInterrupts(old);
    return found;
}
#pragma thumb reset

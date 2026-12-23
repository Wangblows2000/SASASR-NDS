// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
} UnkEnt_020676c0;
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32 old);
extern "C" void UiVramUpload_Assign(UnkEnt_020676c0 *a, UnkEnt_020676c0 *b);
extern u32 sUiVramQueue[];
extern UnkEnt_020676c0 sUiVramQueue_textures[];
#pragma thumb on
extern "C" void UiVramQueue_CancelTexture(u32 key) {
    u32 old = OS_DisableInterrupts();
    u32 idx = (u32)-1;
    u32 i;
    for (i = 0; i < sUiVramQueue[3]; i++) {
        if (key == sUiVramQueue_textures[i].f10) {
            idx = i;
            break;
        }
    }
    if (idx != (u32)-1) {
        u32 last = --sUiVramQueue[3];
        UiVramUpload_Assign(&sUiVramQueue_textures[idx], &sUiVramQueue_textures[last]);
    }
    OS_RestoreInterrupts(old);
}
#pragma thumb reset

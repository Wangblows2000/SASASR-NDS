// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct UiVramUpload UiVramUpload;

struct UiVramUpload {
    /* 000 */ void *buffer;  /* start of the memory block, freed when freeAfter is set */
    /* 004 */ u8 *src;  /* moves on for partly loaded textures */
    /* 008 */ u32 addr;
    /* 00c */ u32 size;  /* bytes left */
    /* 010 */ u32 vramKey;
    /* 014 */ u8 freeAfter;
};

extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32 old);
extern "C" void UiVramUpload_Assign(UiVramUpload *a, UiVramUpload *b);
extern u32 sUiVramQueue[];
extern UiVramUpload sUiVramQueue_palettes[];
#pragma thumb on
extern "C" void UiVramQueue_CancelPalette(u32 key) {
    u32 old = OS_DisableInterrupts();
    u32 idx = (u32)-1;
    u32 i;
    for (i = 0; i < sUiVramQueue[0]; i++) {
        if (key == sUiVramQueue_palettes[i].vramKey) {
            idx = i;
            break;
        }
    }
    if (idx != (u32)-1) {
        u32 last = --sUiVramQueue[0];
        UiVramUpload_Assign(&sUiVramQueue_palettes[idx], &sUiVramQueue_palettes[last]);
    }
    OS_RestoreInterrupts(old);
}
#pragma thumb reset

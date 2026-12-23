#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void Heap_Push(s32 a);
void Heap_Pop(void);
void UiSceneManager_LoadScene(void *p, s32 a, s32 b, u8 c);

void Script_LoadScene(s32 p0, UnkStruct_w15arg *p1) {
    Heap_Push(1);
    UiSceneManager_LoadScene(gUiSceneManager, p1->val[0], 1, p1->val[1]);
    Heap_Pop();
}

#pragma thumb reset

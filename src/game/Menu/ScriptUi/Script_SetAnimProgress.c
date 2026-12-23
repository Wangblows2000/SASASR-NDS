#include <nitro/types.h>

#pragma thumb on

typedef struct A { u8 pad[0xc]; s32 *val; s32 mode; } A;
typedef struct A2 { u8 pad[0xc]; u32 *val; s32 mode; } A2;
extern u8 gUiSceneManager[];
void UiSceneManager_SetAnimProgress(void *o, s32 a, s32 b, s32 c, s32 d);

void Script_SetAnimProgress(s32 p0, A *p1) {
s32 *v = p1->val; UiSceneManager_SetAnimProgress(gUiSceneManager, ((A2 *)p1)->val[0], v[1], v[2], v[3]);
}

#pragma thumb reset

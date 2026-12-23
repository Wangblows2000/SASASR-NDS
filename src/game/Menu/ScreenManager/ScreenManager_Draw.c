/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDisplayState[];
extern u8 gDisplaySwapped[];
extern u8 gUiSceneManager[];
s32 UiSceneManager_Draw();

void ScreenManager_Draw(u8 *p0, s32 p1) {
    if (*(u8 *)gDisplayState != 0) {
        s32 v0 = 0;
        if (*(u8 *)gDisplaySwapped == 0) {
            v0 = 1;
        }
        UiSceneManager_Draw(gUiSceneManager, v0);
    }
    if ((s32)p1 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
        if (t1 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x10))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x10));
        }
    }
}

#pragma thumb reset

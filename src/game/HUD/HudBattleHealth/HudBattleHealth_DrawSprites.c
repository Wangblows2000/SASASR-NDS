// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

void Sprite_Draw(void *p);

#pragma thumb on
void HudBattleHealth_DrawSprites(void *self, void **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            Sprite_Draw(arr[i]);
        }
    }
}
#pragma thumb reset

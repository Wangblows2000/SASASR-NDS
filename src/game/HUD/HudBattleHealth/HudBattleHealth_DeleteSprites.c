// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

void Sprite_Unload(void *p);

#pragma thumb on
void HudBattleHealth_DeleteSprites(void *self, void **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            Sprite_Unload(arr[i]);
            arr[i] = NULL;
        }
    }
}
#pragma thumb reset

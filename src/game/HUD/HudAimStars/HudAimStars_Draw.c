// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    void *f14;
    void *arr[10];
} UnkStruct_0200a2e0;

void Sprite_Draw(void *p);

#pragma thumb on
void HudAimStars_Draw(UnkStruct_0200a2e0 *s) {
    s32 i;
    if (s->f7) {
        for (i = 0; i < 10; i++) {
            Sprite_Draw(s->arr[i]);
        }
        if (s->f14 != NULL) {
            Sprite_Draw(s->f14);
        }
    }
}
#pragma thumb reset

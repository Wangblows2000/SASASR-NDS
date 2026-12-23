// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x2c - 8];
    void *objs[4];
} UnkStruct_0200a910;

void Sprite_Draw(void *p);

#pragma thumb on
void HudBoostLines_Draw(UnkStruct_0200a910 *s) {
    s32 i;
    if (s->f7) {
        for (i = 0; i < 4; i++) {
            if (s->objs[i] != NULL) {
                Sprite_Draw(s->objs[i]);
            }
        }
    }
}
#pragma thumb reset

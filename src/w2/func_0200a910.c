// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x2c - 8];
    void *objs[4];
} UnkStruct_0200a910;

void func_0203d2ec(void *p);

#pragma thumb on
void func_0200a910(UnkStruct_0200a910 *s) {
    s32 i;
    if (s->f7) {
        for (i = 0; i < 4; i++) {
            if (s->objs[i] != NULL) {
                func_0203d2ec(s->objs[i]);
            }
        }
    }
}
#pragma thumb reset

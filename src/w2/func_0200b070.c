// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x24 - 8];
    void *f24;
    void *objs[3];
} UnkStruct_0200b070;

void func_0203d2ec(void *p);

#pragma thumb on
void func_0200b070(UnkStruct_0200b070 *s) {
    s32 i;
    if (s->f7) {
        if (s->f24 != NULL) {
            func_0203d2ec(s->f24);
        }
        for (i = 0; i < 3; i++) {
            func_0203d2ec(s->objs[i]);
        }
    }
}
#pragma thumb reset

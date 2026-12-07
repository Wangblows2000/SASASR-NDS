// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[8];
    u8 f8;
    u8 pad9[0x24 - 9];
    void *f24;
    void *objs[3];
} UnkStruct_0200ad38;

void func_0203d2ec(void *p);

#pragma thumb on
void func_0200ad38(UnkStruct_0200ad38 *s) {
    s32 i;
    if (s->f8) {
        if (s->f24 != NULL) {
            func_0203d2ec(s->f24);
        }
        for (i = 0; i < 3; i++) {
            func_0203d2ec(s->objs[i]);
        }
    }
}
#pragma thumb reset

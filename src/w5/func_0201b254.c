#include <nitro/types.h>
typedef struct { u8 pad0[0x77c]; s32 mode; } UnkStruct_027e006c;
typedef struct { u32 f0; u32 f4; } UnkStruct_0201b254;
extern UnkStruct_027e006c *data_027e006c;
void func_0201b5f0(void *p, UnkStruct_0201b254 *q, int a, int b);

#pragma thumb on
void func_0201b254(void *p, UnkStruct_0201b254 *q) {
    s32 m;
    if (q->f4 != 0) {
        m = data_027e006c->mode;
        if (m != 0 && m != 1) {
            func_0201b5f0(p, q, 0, 0);
        }
    }
}
#pragma thumb reset

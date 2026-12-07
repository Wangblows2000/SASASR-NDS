// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    u32 f8;
    void *fc;
    u8 f10;
} UnkStruct_0206037c;

void func_020cb160(void *p);
BOOL func_020cb444(void *p, u32 x, u32 y);

BOOL func_0206037c(UnkStruct_0206037c *p, u32 x) {
    if (p->f10 == 1) {
        func_020cb160(p->fc);
        p->f10 = 0;
    }
    if (!func_020cb444(p->fc, x, 0)) {
        return FALSE;
    }
    p->f8 = x;
    return TRUE;
}

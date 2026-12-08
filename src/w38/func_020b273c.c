#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    u8 f14[8];
    s32 f1c;
} UnkMgr_020b273c;

void *func_020b2160(void *list);
void func_020b21c4(UnkMgr_020b273c *m, void *p);

void func_020b273c(UnkMgr_020b273c *m) {
    while (m->f10 < m->f4 && m->f1c > 0) {
        func_020b21c4(m, func_020b2160(m->f14));
    }
}

#pragma thumb reset

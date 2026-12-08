#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMgr_020b2764 {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[8];
    s32 f1c;
    u8 pad20[0x24];
    void (*cb)(struct UnkMgr_020b2764 *m, s32 ev, void *p, void *arg);
    void *arg;
} UnkMgr_020b2764;

void func_020b25f0(UnkMgr_020b2764 *m, s32 a);
void func_020b26e8(UnkMgr_020b2764 *m);
void func_020b273c(UnkMgr_020b2764 *m);

void func_020b2764(UnkMgr_020b2764 *m) {
    if (m->f10 == 0) {
        return;
    }
    func_020b25f0(m, 0);
    func_020b26e8(m);
    if (m->f1c > 0) {
        func_020b273c(m);
    }
    if (m->f10 == 0) {
        m->cb(m, 2, 0, m->arg);
    }
}

#pragma thumb reset

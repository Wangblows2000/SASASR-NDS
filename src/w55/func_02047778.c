#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u8 pad4[4];
    u16 f8;
    u16 fa;
} UnkMsg_02047778;

u32 func_020de874(void);
void func_020dfda0(void (*cb)(UnkMsg_02047778 *m), s32 a, s32 b, u16 ch, s32 c);
void func_020435e4(UnkStruct_wlhost *p);

void func_02047778(UnkMsg_02047778 *m) {
    UnkStruct_wlhost *p = data_02117848;
    u32 mask;
    s32 n;
    LatchHostError(p, m->code);
    if (m->fa < p->f31b4) {
        p->f31b0 = m->f8;
        p->f31b4 = m->fa;
    }
    mask = func_020de874();
    while (p->f31ac < 16 && !((1 << p->f31ac) & mask)) {
        p->f31ac++;
    }
    n = ++p->f31ac;
    if (n < 16) {
        func_020dfda0(func_02047778, 3, 0x11, n, 0x1e);
    } else {
        func_020435e4(p);
    }
}

#pragma thumb reset

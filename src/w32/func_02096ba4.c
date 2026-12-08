#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL func_02099adc(void);
void func_020997f8(void *p);
void func_02099ac8(void);
s32 func_02099778(void);
void func_02099784(void *p);
W32Peer *func_020999c4(u32 id);
W32Peer *func_02099a00(u32 id);
s32 func_02091c64(u32 id);

void func_02096ba4(void) {
    W32Peer *p;
    W32Peer *q;
    if (func_020996c0()->unk14 == 2) {
        if (func_02099adc()) {
            func_020997f8(&func_020996c0()->unk554);
            func_02099ac8();
        }
        return;
    }
    if (func_02099778() == 1) {
        func_02099784(&func_020996c0()->unk554);
        func_02099ac8();
        return;
    }
    p = &func_020996c0()->unk57C;
    if (p->unk0 != 0) {
        q = func_020999c4(p->unk0);
        if (q != NULL) {
            func_02091c64(q->unk16);
        }
        q = func_02099a00(p->unk16);
        if (q != NULL) {
            func_02091c64(q->unk16);
        }
        func_020997f8(p);
        p->unk0 = 0;
    }
}

#pragma thumb reset

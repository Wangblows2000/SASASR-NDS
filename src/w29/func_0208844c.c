#include <nitro/types.h>
#include <w29/snd35c.h>

#pragma thumb on

s32 func_020cda5c(s32 a, s32 b);
void func_0208926c(s32 v);
void func_02089280(s32 a, s32 b);

void func_0208844c(s32 v) {
    s32 d = data_0212035c->f1a - v;
    s32 vol;
    s32 pan;
    if (d < 0) {
        d = -d;
    }
    if (d < 2) {
        vol = 0;
    } else if (d < 6) {
        vol = func_020cda5c(0x7f, 6 - d);
    } else {
        vol = 0x7f;
    }
    func_0208926c(vol);
    if (d < 2) {
        pan = -0x100;
    } else if (d < 6) {
        pan = func_020cda5c(0x200, 6 - d) - 0x100;
    } else {
        pan = 0x100;
    }
    func_02089280(0xffff, pan);
}

#pragma thumb reset

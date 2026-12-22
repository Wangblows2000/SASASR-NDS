#include <nitro/types.h>
#include <w29/slot364.h>

#pragma thumb on

extern u8 data_020fdd7c[];
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_0207402c(u8 v, void *p);

void func_02088c80(s32 i) {
    UnkStruct_02120364 *w = data_02120364;

    w->s[4].b = w->s[i].b;
    w->s[4].u.c.idx = i;
    if (func_020e1324(w->s[i].b.fc0, data_020fdd7c, 4) != 0) {
        data_02120364->s[4].u.c.f4f5 = FALSE;
    } else {
        data_02120364->s[4].u.c.f4f5 = TRUE;
    }
    if (func_020e1324(w->s[i].b.fc8, data_020fdd7c, 4) != 0 ||
        func_020e1324(w->s[i].b.fcc, data_020fdd7c, 4) != 0) {
        data_02120364->s[4].u.c.f4f6 = FALSE;
    } else {
        data_02120364->s[4].u.c.f4f6 = TRUE;
    }
    func_0207402c(w->s[i].b.fd0, data_02120364->s[4].u.c.f4f0);
}

#pragma thumb reset

#include <nitro/types.h>
#include <w29/snd35c.h>
#include <w29/rect.h>

#pragma thumb on

extern u8 data_020fdd27[];

void func_02088594(s32 sel, UnkRect_w29 *r) {
    u16 x = data_0212035c->f10;
    r->x0 = x;
    r->x1 = x + 12;
    switch (sel) {
    case 0:
        break;
    case 1:
        r->y0 = data_0212035c->f12 + data_0212035c->f1a;
        r->y1 = r->y0 + data_020fdd27[data_0212035c->f1b];
        break;
    case 2:
        r->y0 = data_0212035c->f12 - 13;
        r->y1 = data_0212035c->f12;
        break;
    case 3:
        r->y0 = data_0212035c->f12 + data_0212035c->f19;
        r->y1 = *(volatile u16 *)&r->y0 + 13;
        break;
    case 4: {
        u16 y = data_0212035c->f12;
        r->y0 = y;
        r->y1 = y + data_0212035c->f19;
        break;
    }
    }
}

#pragma thumb reset

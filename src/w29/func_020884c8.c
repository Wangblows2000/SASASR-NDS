#include <nitro/types.h>
#include <w29/snd35c.h>
#include <w29/rect.h>

#pragma thumb on

extern u8 data_020fdd27[];
void func_0208db44(UnkTp_w29 *tp);
void func_02088610(s32 v);

void func_020884c8(void) {
    UnkTp_w29 tp;
    UnkStruct_0212035c *s;
    u8 h;
    s32 v;
    func_0208db44(&tp);
    s = data_0212035c;
    h = data_020fdd27[s->f1b];
    v = tp.y - s->f12 - ((u32)h >> 1);
    if (v < 0) {
        v = 0;
    } else if (v >= s->f19 - h) {
        v = s->f19 - h;
    }
    func_02088610(v);
    data_0212035c->f1d = 3;
}

#pragma thumb reset

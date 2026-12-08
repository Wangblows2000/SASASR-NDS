#include <nitro/types.h>
#include <w29/snd35c.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
} UnkTp;

extern u8 data_020fdee8[];
extern u8 data_020fdd27[];
BOOL func_0208d988(void *p);
void func_0208db44(UnkTp *tp);
void func_0208844c(s32 v);
void func_02088610(s32 v);
void func_02089298(void);

void func_020883cc(void) {
    UnkTp tp;
    s32 v;
    UnkStruct_0212035c *s;
    if (func_0208d988(data_020fdee8)) {
        func_0208db44(&tp);
        s = data_0212035c;
        if (tp.x >= s->f10 - 30) {
            v = s->f18 + (tp.y - s->f16);
            if (v < 0) {
                v = 0;
            } else {
                s32 m = s->f19 - data_020fdd27[s->f1b];
                if (v >= m) {
                    v = m;
                }
            }
            func_0208844c(v);
            func_02088610(v);
            data_0212035c->f1d = 2;
            return;
        }
    }
    func_02089298();
    data_0212035c->f1c = 0;
    data_0212035c->f1d = 3;
}

#pragma thumb reset

#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

extern u8 data_021090c4[];
extern u8 data_021090cc[];
void func_02028d7c(void *p, char *name);
void func_0205708c(char *dst, const char *src, s32 n);
s32 func_0205603c(char *name);

UnkRes_w16 *func_02056094(UnkRes_w16 *o, const char *name) {
    o->vtbl = data_021090c4;
    o->f4 = 0;
    o->f8 = 0;
    if (o->loaded == 1) {
        func_02028d7c(data_021090cc, o->name);
    } else {
        o->fc = 0;
    }
    func_0205708c(o->name, name, 0x20);
    o->hash = func_0205603c(o->name);
    o->loaded = 0;
    return o;
}

#pragma thumb reset

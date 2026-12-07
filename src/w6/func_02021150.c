#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x64];
    s32 f64;
} UnkObj_02021150;

extern void *data_027e006c;
s32 func_02020f90(UnkObjList_02020ee8 *, void *);
void func_0205e118(u32, s32, s32);
s32 func_02031f90(void *);
void func_02031f70(void *, s32, s32);
void func_0202112c(UnkObjList_02020ee8 *, s32);

s32 func_02021150(UnkObjList_02020ee8 *p, void *arg) {
    s32 idx = func_02020f90(p, arg);
    if (idx != -1) {
        s32 n = ((UnkObj_02021150 *)p->items[idx])->f64;
        s32 t;
        if (n > 0) {
            func_0205e118(0x9dcfa1d2, 0, 0);
        } else {
            func_0205e118(0x330c48b6, 0, 0);
        }
        t = func_02031f90(data_027e006c);
        t += n * 60;
        if (t < 1) {
            t = 1;
        }
        func_02031f70(data_027e006c, t, 1);
        func_0202112c(p, idx);
    }
    return idx;
}

#pragma thumb reset

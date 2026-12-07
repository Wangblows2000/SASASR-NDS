#include <w12/wl.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    UnkStruct_wl *wl;
} UnkStruct_02117838;

extern UnkStruct_02117838 data_02117838;
void func_02042374(UnkStruct_wlsub *, u32, u32);

void func_0204515c(u32 n, u32 a, u32 b) {
    UnkStruct_wl *o = data_02117838.wl;
    *(u32 *)((u8 *)o + 0x3340) |= 1 << n;
    func_02042374(o->h, a, b);
    func_02044088(o);
}

#pragma thumb reset

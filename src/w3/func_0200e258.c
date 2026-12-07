// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];

typedef struct UnkObj_0200e258 {
    void (**vt)();
} UnkObj_0200e258;

typedef struct {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e258 *f10;
} UnkStruct_0200e258;

s32 func_02018270(UnkStruct_0200e258 *p);
s32 func_02042fb8(void *);
s32 func_02043158(void *);
void func_0203d2ec(void *);

void func_0200e258(UnkStruct_0200e258 *p) {
    s32 v;
    if (func_02018270(p) != 0) {
        return;
    }
    if (func_02042fb8(*(void **)data_027e018c) != 0) {
        v = func_02043158(*(void **)data_027e018c);
        if (p->f10 != NULL) {
            p->f10->vt[6](p->f10, v);
            func_0203d2ec(p->f10);
        }
    }
}

#pragma thumb reset

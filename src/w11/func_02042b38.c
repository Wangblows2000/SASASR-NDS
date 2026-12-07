#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
    u8 pad8[0x14 - 8];
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
    u32 f34;
    u8 pad38[4];
    void *f3c;
} UnkStruct_02042b38;

extern UnkStruct_02042b38 *data_027e018c;
void func_02037fe0(s32 id);
void func_02037ff8(void);
void *func_02038328(u32 size);
void *func_02043640(void *p, u32 size);
void func_02040428(void *p, void *h);
void *func_020415a8(void *p, void *a, void *b);
void *func_0204376c(void *p);

UnkStruct_02042b38 *func_02042b38(UnkStruct_02042b38 *o)
{
    void *p;
    o->f30 = 0;
    o->f34 = 0;
    data_027e018c = o;
    o->f2c = 0;
    o->f2d = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->f1c = 0;
    o->f18 = 0;
    o->f14 = 0;
    o->f20 = 0;
    func_02037fe0(0);
    p = func_02038328(8);
    if (p != NULL) {
        p = func_02043640(p, 0x4c000);
    }
    o->f0 = p;
    func_02040428(&o->f30, p);
    p = func_02038328(0x470);
    if (p != NULL) {
        p = func_020415a8(p, o->f0, &o->f30);
    }
    o->f4 = p;
    p = func_02038328(0x2c);
    if (p != NULL) {
        p = func_0204376c(p);
    }
    o->f3c = p;
    func_02037ff8();
    return o;
}

#pragma thumb reset

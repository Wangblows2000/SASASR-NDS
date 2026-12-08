#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    void *f8;
    u8 padc[0x14 - 0xc];
    void *f14;
} UnkSub_0212030c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c data_0212030c;
extern u16 data_020fdad6[];
s32 func_020cda5c(s32 a, s32 b);
void func_0208d278(void *w, s32 a);
void func_02084914(s32 a, s32 b);
void func_0208810c(void *p, s32 a, s32 b, s32 c);
void func_02084a20(s32 a, s32 b);
void func_020880f8(void);
void func_0208d2e4(void *w);
void func_02084d24(void);

void func_020848a0(void) {
    s32 i;
    s32 k;
    s32 base;
    base = func_020cda5c(data_0212030c.f4, 0x1d);
    func_0208d278(data_0212030c.f8->f14, 0);
    for (i = 0, k = base; i < 5; i++, k++) {
        func_02084914(k, i);
    }
    func_0208810c((u16 *)data_0212030c.f8->f8 + data_020fdad6[base], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++, base++) {
        func_02084a20(base, i);
    }
    func_020880f8();
    func_0208d2e4(data_0212030c.f8->f14);
    func_02084d24();
}

#pragma thumb reset

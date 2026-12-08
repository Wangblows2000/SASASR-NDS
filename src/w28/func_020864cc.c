#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
} UnkWork_0212032c;

typedef struct {
    u32 f0;
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

extern UnkStruct_0212032c data_0212032c;
UnkWork_0212032c *func_0208d638(s32 size, s32 align);
void func_02086514(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void func_020865c4(void);
void func_02086a08(void);
void func_0207f11c(void (*cb)(void));
void func_0208666c(void);

void func_020864cc(void) {
    UnkWork_0212032c *w = func_0208d638(0x20, 4);
    data_0212032c.f4 = w;
    w->f1d = 0;
    func_02086514();
    func_0207cae0(1);
    func_0207c708(0x2f, -1, 0);
    func_0207c818(0);
    func_020865c4();
    func_02086a08();
    func_0207f11c(func_0208666c);
}

#pragma thumb reset

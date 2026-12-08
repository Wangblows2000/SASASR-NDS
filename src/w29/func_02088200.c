#include <nitro/types.h>
#include <w29/snd35c.h>

#pragma thumb on

extern u8 data_020fdd24[];
void *func_0208d638(u32 size, u32 align);
void func_0208d308(void *a, s32 b, void *dst);
u32 func_0208cadc(s32 a, s32 b, s32 c);
void func_0208c940(u32 h, s32 a, void *b, s32 c);
void func_0208c9d8(u32 h, s32 a, s32 b);
u32 func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_020882e4(void);

void func_02088200(u8 a, u8 b, void *c, s32 d, s32 e) {
    data_0212035c = func_0208d638(0x20, 4);
    data_0212035c->f1b = a;
    data_0212035c->f19 = b;
    data_0212035c->f1a = e;
    func_0208d308(c, d, &data_0212035c->f10);
    data_0212035c->f0 = func_0208cadc(0, data_020fdd24[a], 1);
    func_0208c940(data_0212035c->f0, -1, c, d + e);
    func_0208c9d8(data_0212035c->f0, -1, 1);
    data_0212035c->fc = func_0208e360(0, func_020882e4, 0, 0x80);
}

#pragma thumb reset

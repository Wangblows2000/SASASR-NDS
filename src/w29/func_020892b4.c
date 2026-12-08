#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 *f4;
} UnkStruct_0212036c;

typedef struct {
    u16 a;
    u16 b;
} UnkPair_w29;

extern UnkStruct_0212036c data_0212036c;
extern u8 data_020fdd80[][5];
extern u8 data_020fdd8f[][5];
extern UnkPair_w29 data_020fdd9e[];
void *func_0208d638(u32 size, u32 align);
u32 func_0208cadc(s32 a, s32 b, s32 c);
void func_0208c9d8(u32 h, s32 a, s32 b);
void func_0208c940(u32 h, s32 a, s32 b, s32 c);
void func_0208c8d8(u32 h, s32 a, s32 b, s32 c);
u32 func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_02089360(void);
void func_02089930(s32 sel);
void func_02089254(s32 a);

void func_020892b4(s32 sel) {
    s32 i;
    data_0212036c.f4 = func_0208d638(0x1c, 4);
    for (i = 0; i < 5; i++) {
        data_0212036c.f4[i] = func_0208cadc(1, data_020fdd80[sel][i], 1);
        func_0208c9d8(data_0212036c.f4[i], -1, 0);
        func_0208c940(data_0212036c.f4[i], -1, -42, data_020fdd9e[i].b);
        func_0208c8d8(data_0212036c.f4[i], -1, 0, data_020fdd8f[sel][i]);
    }
    data_0212036c.f4[5] = func_0208e360(0, func_02089360, 0, 0x78);
    func_02089930(sel);
    func_02089254(0xd);
}

#pragma thumb reset

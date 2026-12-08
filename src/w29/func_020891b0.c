#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0xa0];
    u8 fa0[4];
    u32 fa4;
    u32 fa8;
} UnkStruct_02120368;

extern UnkStruct_02120368 *data_02120368;
extern u8 data_0210e290[];
void *func_0208d638(u32 size, u32 align);
u32 func_0208c4dc(void *a, u32 *out, s32 n);
void func_020c6554(void);
void func_020c7454(void *a, u32 b);
void func_020c7f68(s32 a);
void func_020c6764(void *p);
void func_020c66a4(s32 ch, s32 v);
void func_020c66b4(s32 ch, s32 v);
void func_020c66c8(s32 ch, s32 v);
u32 func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_020892ac(void);

void func_020891b0(void) {
    u32 tmp;
    s32 i;
    data_02120368 = func_0208d638(0xac, 4);
    data_02120368->fa4 = func_0208c4dc(data_0210e290, &tmp, 0x20);
    func_020c6554();
    func_020c7454(data_02120368, data_02120368->fa4);
    func_020c7f68(0);
    func_020c6764(data_02120368->fa0);
    for (i = 0; i < 32; i++) {
        func_020c66a4(i, 0x7f);
        func_020c66b4(i, 1);
        func_020c66c8(i, 0);
    }
    data_02120368->fa8 = func_0208e360(0, func_020892ac, 0, 200);
}

#pragma thumb reset

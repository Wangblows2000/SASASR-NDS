#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 padc[0x3c - 0xc];
    s32 f3c;
} UnkStruct_02114f1c_02037304;

typedef struct {
    s32 pad0[2];
    s32 a[6];
    s32 b[6];
} UnkStruct_02114f20_02037304;

extern u8 *data_027e0064;
extern UnkStruct_02114f1c_02037304 data_02114f1c;
extern UnkStruct_02114f20_02037304 data_02114f20;

void func_020e0408(void *);

#pragma thumb on
static inline BOOL check_02037304(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_02037304(s32 n, s32 v, s32 a2, s32 a3)
{
    s32 i;
    if (data_027e0064[0x11c] != 0 && data_02114f1c.f0 == 0) {
        data_02114f1c.f4 = n;
        data_02114f1c.f8 = a2;
        data_02114f1c.f3c = a3;
        for (i = 0; i < n; i++) {
            data_02114f20.a[i] = v;
            data_02114f20.b[i] = v;
        }
        if (!check_02037304()) {
            func_020e0408(&data_02114f20);
        }
    }
}
#pragma thumb reset

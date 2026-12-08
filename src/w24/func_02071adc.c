#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0xc];
    u64 fc;
    u64 f14;
} UnkStruct_0211bfa4;

typedef struct {
    u8 f0[0x40];
    u32 f40;
    u32 f44;
} UnkStruct_0211bfc0;

extern UnkStruct_0211bfa4 data_0211bfa4;
extern UnkStruct_0211bfc0 data_0211bfc0;
extern u8 data_0211bff4[];
extern u8 data_0211c008[];
void func_02071ab8(void);
void func_020d5208(const void *src, void *dst, u32 n);
u64 func_020d7dd8(void);
s32 func_0207112c(void *a, void *b);

BOOL func_02071adc(const void *a, const void *b, u64 c, u32 e, u32 f) {
    func_02071ab8();
    func_020d5208(a, &data_0211bfc0, 0x34);
    func_020d5208(b, data_0211bff4, 0xc);
    data_0211bfc0.f40 = e;
    data_0211bfc0.f44 = f;
    data_0211bfa4.f14 = func_020d7dd8();
    data_0211bfa4.fc = c;
    if (func_0207112c(&data_0211bfc0, data_0211c008) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

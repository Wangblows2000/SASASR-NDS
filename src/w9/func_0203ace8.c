#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02115124 {
    u32 ms;
    u32 us;
    u64 last;
} UnkStruct_02115124;

extern UnkStruct_02115124 data_02115124;
extern u64 func_020d7dd8(void);
extern u64 func_020e7ef4(u64 a, u64 b);

void func_0203ace8(void) {
    u64 t = func_020d7dd8();
    data_02115124.us = (u32)func_020e7ef4((t - data_02115124.last) * 64000, 0x82ea);
    data_02115124.ms = data_02115124.us / 1000;
    data_02115124.last = t;
}

#pragma thumb reset

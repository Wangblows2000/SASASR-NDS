#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_021205fc {
    u32 unk0;
    u32 unk4;
    u8 pad8[0x18 - 0x8];
    u64 tick;
} UnkStruct_021205fc;

extern UnkStruct_021205fc data_021205fc;
u64 func_020d7dd8(void);

void func_02099ec0(void) {
    data_021205fc.tick = func_020d7dd8();
}

#pragma thumb reset

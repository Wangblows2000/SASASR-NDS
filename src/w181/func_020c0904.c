#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 total;
    u32 attr;
} UnkStruct_020c0904;

void func_020c08e8(s32 i, u32 start, u32 end, u32 attr, u32 used, UnkStruct_020c0904 *acc);
void func_020c0920(void (*cb)(s32, u32, u32, u32, u32, UnkStruct_020c0904 *), UnkStruct_020c0904 *arg);

void func_020c0904(void) {
    UnkStruct_020c0904 acc;
    __clear(&acc, sizeof(acc));
    func_020c0920(func_020c08e8, &acc);
}

#pragma thumb reset

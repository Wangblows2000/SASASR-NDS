#include <nitro/types.h>

typedef struct {
    u8 pad[0x24];
    u64 cnt;
} UnkStruct_021151f0;

extern UnkStruct_021151f0 data_021151f0;

#pragma thumb on
void func_0203d1a4(void)
{
    data_021151f0.cnt++;
}
#pragma thumb reset

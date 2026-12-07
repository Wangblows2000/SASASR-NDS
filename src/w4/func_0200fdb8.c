#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

extern u32 data_02114654;
extern UnkStruct_Handle4 data_02114650;
extern char data_02103f70[];

u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);

void func_0200fdb8(UnkStruct_Handle4 *out) {
    if (!(data_02114654 & 1)) {
        data_02114650.v = func_0203b000(&data_02114650, data_02103f70);
        data_02114654 |= 1;
    }
    *out = data_02114650;
}

#pragma thumb reset

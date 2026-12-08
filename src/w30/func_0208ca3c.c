#include <nitro/types.h>

#pragma thumb on

extern void *data_02120394[];
extern void *func_0208c4dc(const char *path, u32 *outSize, s32 align);

void func_0208ca3c(s32 idx, const char *path) {
    u32 size;
    data_02120394[idx] = func_0208c4dc(path, &size, 4);
}

#pragma thumb reset

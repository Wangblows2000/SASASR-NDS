#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 a, b, c; } UnkStruct_021202b4;
extern UnkStruct_021202b4 *data_021202b4;

void func_0207f62c(const UnkStruct_021202b4 *src) {
    *data_021202b4 = *src;
}

#pragma thumb reset

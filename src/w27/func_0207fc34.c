#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[2];
} UnkPair_020fd8e0;

typedef struct {
    u8 f0;
    u8 pad[3];
    void *data;
} UnkStruct_021202bc;

extern UnkPair_020fd8e0 data_020fd8e0;
extern UnkStruct_021202bc data_021202bc;
void func_02088174(void *p, s32 a, s32 b);

void func_0207fc34(void) {
    UnkPair_020fd8e0 tab = data_020fd8e0;
    func_02088174(data_021202bc.data, tab.v[data_021202bc.f0], tab.v[data_021202bc.f0]);
}

#pragma thumb reset

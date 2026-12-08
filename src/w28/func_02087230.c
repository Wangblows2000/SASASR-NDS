#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02120334;

typedef struct {
    u8 v[4];
} UnkTab4_020fdc40;

extern UnkStruct_02120334 data_02120334;
extern UnkTab4_020fdc40 data_020fdc40;
void func_02088174(void *p, s32 a, s32 b);

void func_02087230(void) {
    UnkTab4_020fdc40 tab = data_020fdc40;
    func_02088174(data_02120334.f4, tab.v[data_02120334.f1], tab.v[data_02120334.f1]);
}

#pragma thumb reset

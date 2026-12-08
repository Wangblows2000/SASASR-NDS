#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[1];
} UnkTab_020fd984;

typedef struct {
    u8 pad0[8];
    void *f8;
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkTab_020fd984 data_020fd984;
extern UnkStruct_021202f8 data_021202f8;
void func_02088174(void *p, s32 a, s32 b);

void func_02082af4(void) {
    UnkTab_020fd984 tab = data_020fd984;
    func_02088174(data_021202f8.obj->f8, tab.v[0], tab.v[0]);
}

#pragma thumb reset

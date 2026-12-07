#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0xcc];
} UnkStruct_02049068_item;

typedef struct {
    s32 count;
    u8 used[4];
    UnkStruct_02049068_item items[2];
} UnkStruct_02049068;

extern u32 data_021145c4;
void func_0204966c(UnkStruct_02049068_item *);
void func_02005254(u32);
void func_0203830c(void);

void func_02049068(UnkStruct_02049068 *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            func_0204966c(&o->items[i]);
            o->used[i] = 0;
            o->count--;
        }
        o->count = 0;
    }
    func_02005254(data_021145c4);
    func_0203830c();
}

#pragma thumb reset

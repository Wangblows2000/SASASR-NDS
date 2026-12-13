#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0xcc];
} UnkStruct_02049010_item;

typedef struct {
    s32 count;
    u8 used[4];
    UnkStruct_02049010_item items[2];
} UnkStruct_02049010;

extern u32 data_021145c4;
void func_0204966c(UnkStruct_02049010_item *);
void func_02005254(u32);
void func_0203830c(void);
void func_02049628(void *);
void func_020ea574(void *, u32, u32, void (*)(void *));

static inline void removeAt(UnkStruct_02049010 *o, s32 i) {
    if (o->used[i]) {
        func_0204966c(&o->items[i]);
        o->used[(u32)i] = 0;
        o->count--;
    }
}

UnkStruct_02049010 *func_02049010(UnkStruct_02049010 *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        removeAt(o, i);
        o->count = 0;
    }
    func_02005254(data_021145c4);
    func_0203830c();
    func_020ea574(o->items, 2, 0xcc, func_02049628);
    return o;
}

#pragma thumb reset

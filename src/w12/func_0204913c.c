#include <w12/sndset.h>

#pragma thumb on

extern u8 data_02114f5d;
extern u32 data_021145c4;
void func_0204966c(UnkStruct_sndset_item *);
void func_02005254(u32);
void func_0203830c(void);

void func_0204913c(UnkStruct_sndset *o, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                data_02114f5d = 1;
                func_0204966c(&o->items[i]);
                o->used[i] = 0;
                o->count--;
                data_02114f5d = 0;
                if (o->count == 0) {
                    func_02005254(data_021145c4);
                    func_0203830c();
                }
                return;
            }
        }
    }
}

#pragma thumb reset

#include <w12/sndset.h>

#pragma thumb on

extern u8 data_02114f5d;
extern u32 data_021145cc;
extern char data_021082e8[];
extern char data_021082f0[];
u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
void func_020d680c(char *, const char *, ...);
void func_02005810(u32, UnkStruct_Handle4, char *);
void func_02049640(UnkStruct_sndset_item *);
void func_0204979c(UnkStruct_sndset_item *, UnkStruct_Handle4, char *, UnkStruct_Handle4);

static inline s32 findFree(UnkStruct_sndset *o) {
    s32 i;
    for (i = 0; o->used[i]; i++) {
    }
    return i;
}

void func_020490ac(UnkStruct_sndset *o, const char *name) {
    UnkStruct_Handle4 h;
    h.v = func_0203b000(&h, name);
    if (o->count < 2) {
        data_02114f5d = 1;
        {
            char buf[0x20] = {0};
            func_020d680c(buf, data_021082e8, name);
            func_02005810(data_021145cc, h, buf);
        }
        findFree(o);
        func_02049640(&o->items[0]);
        func_0204979c(&o->items[0], h, data_021082f0, h);
        o->used[0] = 1;
        o->count++;
        data_02114f5d = 0;
    }
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad[3];
} UnkTab_0207fa2c;

extern u8 data_020fd8e4[][8];
extern u8 data_021202bc;
extern UnkTab_0207fa2c data_020fd8f4[];
extern UnkTab_0207fa2c data_020fd8f6[];
extern UnkTab_0207fa2c data_020fd8f8[];
extern UnkTab_0207fa2c data_020fd8fa[];

BOOL func_0208d9e8(void *rect);
BOOL func_0208d8f8(s32 key);
BOOL func_0208d928(s32 key);
void func_0207c3bc(s32 a);
void func_0207c9d0(int a, int b, int c, int d);
void func_0207fbec(s32 dir);

void func_0207fa2c(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (func_0208d9e8(data_020fd8e4[i])) {
            func_0207c3bc(1);
            data_021202bc = i;
            func_0207c9d0(data_020fd8f4[data_021202bc].v, data_020fd8f8[data_021202bc].v,
                          data_020fd8f6[data_021202bc].v, data_020fd8fa[data_021202bc].v);
            return;
        }
    }
    if (func_0208d8f8(1)) {
        func_0207c3bc(1);
    } else if (func_0208d8f8(2)) {
        func_0207c3bc(0);
    } else if (func_0208d928(0x40)) {
        func_0207fbec(1);
    } else if (func_0208d928(0x80)) {
        func_0207fbec(3);
    } else if (func_0208d928(0x20)) {
        func_0207fbec(0);
    } else if (func_0208d928(0x10)) {
        func_0207fbec(2);
    }
}

#pragma thumb reset

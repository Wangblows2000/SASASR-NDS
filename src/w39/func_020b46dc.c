#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 key;
    s32 type;
} UnkEnt_020b46dc;

typedef struct {
    u8 pad0[8];
    void *list;
} UnkStruct_020b46dc;

void func_020b3e90(UnkStruct_020b46dc *o);
void *func_0209adf8(int a, int n, int c);
int func_020b3860(u8 *s, int n);
u32 func_020b37ec(UnkStruct_020b46dc *o, u8 *s);
void func_0209ae78(void *l, UnkEnt_020b46dc *e);

int func_020b46dc(UnkStruct_020b46dc *o, u8 *p, int n) {
    UnkEnt_020b46dc item;
    int len;
    int cnt;
    int i;
    cnt = *p;
    p++;
    n--;
    if (o->list != 0) {
        func_020b3e90(o);
    }
    o->list = func_0209adf8(8, cnt, 0);
    if (o->list == 0) {
        return 5;
    }
    for (i = 0; i < cnt; i++) {
        if (n < 2) {
            return 4;
        }
        len = func_020b3860(p + 1, n - 1);
        if (len == -1) {
            return 4;
        }
        item.type = *p;
        item.key = func_020b37ec(o, p + 1);
        func_0209ae78(o->list, &item);
        p += len + 1;
        n -= len + 1;
    }
    return 0;
}

#pragma thumb reset

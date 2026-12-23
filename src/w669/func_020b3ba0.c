#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x74];
    s8 buf[8];
} UnkStruct_020b3ba0;

int func_020e2b34(void);

void func_020b3ba0(UnkStruct_020b3ba0 *o) {
    int i;
    int x;
    o->buf[0] = func_020e2b34() % 93 + 33;
    x = 0;
    for (i = 1; i < 8; i++) {
        int lt = (o->buf[i - 1] < o->buf[0]) ? 1 : 0;
        int lo = (o->buf[0] < 0x4f) ? 1 : 0;
        int odd = o->buf[0] & 1;
        int par = (i ^ o->buf[i - 1]) & 1;
        x = x ^ par ^ odd ^ lo;
        x ^= lt;
        o->buf[i] = func_020e2b34() % 93 + 33;
        if ((x != 0 && !(o->buf[i] & 1)) || (x == 0 && (o->buf[i] & 1) == 1)) {
            o->buf[i]++;
        }
    }
}

#pragma thumb reset

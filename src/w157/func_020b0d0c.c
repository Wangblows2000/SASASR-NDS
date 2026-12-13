#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[4];
} UnkAddr_020b0d0c;

typedef struct {
    u8 pad[0xc];
    UnkAddr_020b0d0c **list;
} UnkHost_020b0d0c;

extern s32 data_02121a10;
extern UnkAddr_020b0d0c data_02121a14[];
UnkHost_020b0d0c *func_0209bff0(void);

void func_020b0d0c(void) {
    UnkHost_020b0d0c *h = func_0209bff0();
    if (h == 0) {
        return;
    }
    for (data_02121a10 = 0; data_02121a10 < 5; data_02121a10++) {
        if (h->list[data_02121a10] == 0) {
            break;
        }
        {
            u8 *s = h->list[data_02121a10]->b;
            u8 *d = data_02121a14[data_02121a10].b;
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        }
    }
}

#pragma thumb reset

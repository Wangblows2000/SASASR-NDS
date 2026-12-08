#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    s32 f8;
    u8 padc[0x18 - 0xc];
    s32 f18;
} Req_020aa12c;

int func_020a8b54(u8 **p, u32 a, u32 b, Req_020aa12c **out, u32 c, u32 d, u32 e);
int func_020a9f80(u8 **p, Req_020aa12c *r);
int func_020a3f4c(void *p, int a);

int func_020aa12c(u8 **p, u32 a, u32 b, u32 c, u32 e) {
    Req_020aa12c *r;
    int ret;
    (*(s32 *)(*p + 0x238))++;
    ret = func_020a8b54(p, 3, a, &r, b, c, e);
    if (ret != 0) {
        return ret;
    }
    ret = func_020a9f80(p, r);
    if (ret != 0) {
        return ret;
    }
    if (r->f8 != 0) {
        ret = func_020a3f4c(p, r->f18);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

#pragma thumb reset

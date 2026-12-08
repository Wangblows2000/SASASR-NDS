#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 f4;
} Req_020a93d8;

int func_020a8d0c(void *p, Req_020a93d8 *r);
int func_020a8f2c(void *p, Req_020a93d8 *r);
int func_020a911c(void *p, Req_020a93d8 *r);
void func_020a9358(void *p, Req_020a93d8 *r);

int func_020a93d8(void *p, Req_020a93d8 *r) {
    int ret = 0;
    if (r->state == 0x64)
        return 3;
    if (r->state != 0x69) {
        if (r->f4 != 0)
            ret = func_020a8d0c(p, r);
        else
            ret = func_020a8f2c(p, r);
    }
    if (ret == 0 && r->state == 0x69) {
        ret = func_020a911c(p, r);
        func_020a9358(p, r);
    }
    return ret;
}

#pragma thumb reset

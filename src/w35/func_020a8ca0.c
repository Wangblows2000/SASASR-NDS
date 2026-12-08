#include <nitro/types.h>

#pragma thumb on

extern char data_02110c78[];

typedef struct {
    u32 state;
    u8 pad[0x18];
    int result;
} Req_020a8ca0;

int func_020a69c4(void *p, Req_020a8ca0 *r, int a2);
int func_020a9bc0(void *p, Req_020a8ca0 *r, int a2);
int func_020a9d34(void *p, Req_020a8ca0 *r, int a2);
int func_020a7464(void *p, Req_020a8ca0 *r, int a2);
int func_020abacc(void *p, Req_020a8ca0 *r, int a2);
int func_020abb68(void *p, Req_020a8ca0 *r, int a2);
void func_0209c578(int a, int b, int c, const char *fmt, ...);

int func_020a8ca0(void *p, Req_020a8ca0 *r, int a2) {
    int ret = 0;
    switch (r->state) {
    case 0:
        ret = func_020a69c4(p, r, a2);
        break;
    case 1:
        ret = func_020a9bc0(p, r, a2);
        break;
    case 5:
        ret = func_020a9d34(p, r, a2);
        break;
    case 2:
        ret = func_020a7464(p, r, a2);
        break;
    case 4:
        ret = func_020abacc(p, r, a2);
        break;
    case 6:
        ret = func_020abb68(p, r, a2);
        break;
    default:
        func_0209c578(1, 4, 1, data_02110c78, r->state);
        break;
    }
    if (ret != 0)
        r->result = ret;
    return ret;
}

#pragma thumb reset

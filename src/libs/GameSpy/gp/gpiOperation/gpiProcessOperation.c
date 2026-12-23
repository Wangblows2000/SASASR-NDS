#include <nitro/types.h>

#pragma thumb on

extern char data_02110c78[];

typedef struct {
    u32 state;
    u8 pad[0x18];
    int result;
} Req_020a8ca0;

int gpiProcessConnect(void *p, Req_020a8ca0 *r, int a2);
int gpiProcessNewProfile(void *p, Req_020a8ca0 *r, int a2);
int gpiProcessDeleteProfile(void *p, Req_020a8ca0 *r, int a2);
int gpiProcessGetInfo(void *p, Req_020a8ca0 *r, int a2);
int gpiProcessRegisterUniqueNick(void *p, Req_020a8ca0 *r, int a2);
int gpiProcessRegisterCdKey(void *p, Req_020a8ca0 *r, int a2);
void gsDebugFormat(int a, int b, int c, const char *fmt, ...);

int gpiProcessOperation(void *p, Req_020a8ca0 *r, int a2) {
    int ret = 0;
    switch (r->state) {
    case 0:
        ret = gpiProcessConnect(p, r, a2);
        break;
    case 1:
        ret = gpiProcessNewProfile(p, r, a2);
        break;
    case 5:
        ret = gpiProcessDeleteProfile(p, r, a2);
        break;
    case 2:
        ret = gpiProcessGetInfo(p, r, a2);
        break;
    case 4:
        ret = gpiProcessRegisterUniqueNick(p, r, a2);
        break;
    case 6:
        ret = gpiProcessRegisterCdKey(p, r, a2);
        break;
    default:
        gsDebugFormat(1, 4, 1, data_02110c78, r->state);
        break;
    }
    if (ret != 0)
        r->result = ret;
    return ret;
}

#pragma thumb reset

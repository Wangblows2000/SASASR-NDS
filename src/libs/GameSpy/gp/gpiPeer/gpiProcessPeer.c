#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 f4;
} Req_020a93d8;

int gpiProcessPeerInitiatingConnection(void *p, Req_020a93d8 *r);
int gpiProcessPeerAcceptingConnection(void *p, Req_020a93d8 *r);
int gpiProcessPeerConnected(void *p, Req_020a93d8 *r);
void gpiCheckTimedOutPeerOperations(void *p, Req_020a93d8 *r);

int gpiProcessPeer(void *p, Req_020a93d8 *r) {
    int ret = 0;
    if (r->state == 0x64)
        return 3;
    if (r->state != 0x69) {
        if (r->f4 != 0)
            ret = gpiProcessPeerInitiatingConnection(p, r);
        else
            ret = gpiProcessPeerAcceptingConnection(p, r);
    }
    if (ret == 0 && r->state == 0x69) {
        ret = gpiProcessPeerConnected(p, r);
        gpiCheckTimedOutPeerOperations(p, r);
    }
    return ret;
}

#pragma thumb reset

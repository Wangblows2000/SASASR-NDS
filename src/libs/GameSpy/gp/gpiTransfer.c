#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiTransfer.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiPeer.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/std/std_sscanf.h"

#pragma thumb on

int gpiSendTransferReply(void *p, void *v, void *c, s32 n, const char *data) {
    char buf[0x20];
    int ret;
    if (data == 0) {
        data = data_02111470;
    }
    ret = gpiPeerStartTransferMessage(p, c, 0xc9, v);
    if (ret != 0) {
        return ret;
    }
    OS_SPrintf(buf, data_02111474, 1, n);
    ret = ((int (*)(void *, void *, const char *))gpiSendOrBufferString)(p, c, buf);
    if (ret != 0) {
        return ret;
    }
    ret = gpiPeerFinishTransferMessage(p, c, data, -1);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

void gpiHandleTransferMessage(void *p, void *c, u32 unused, const char *src) {
    char buf[0x40];
    s32 z;
    s32 y;
    s32 x;
    if (gpiValueForKey(src, data_0211148c, buf, 0x40)) {
        if (STD_TSScanf(buf, data_02111494, &x, &y, &z) == 3) {
            gpiSendTransferReply(p, &x, c, 2, 0);
        }
    }
}

#pragma thumb reset


// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossMessageQueue[];

BOOL AOSS_WcmDisconnect(void);
BOOL OS_ReceiveMessage(void *mq, void *msg, s32 flags);

s32 AOSS_Disconnect(void) {
    s32 ret = -1;
    s32 more;
    u32 msg;
    if (AOSS_WcmDisconnect()) {
        do {
            OS_ReceiveMessage(sAossMessageQueue, &msg, 1);
            if (msg == 14) {
                more = 0;
                ret = 0;
            } else {
                more = 0;
            }
        } while (more != 0);
    }
    return ret;
}

#pragma thumb reset

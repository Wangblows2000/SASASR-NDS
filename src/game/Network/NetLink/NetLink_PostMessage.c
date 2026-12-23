#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u32 f4;
    void *f8;
    u8 padc[0x30d4 - 0xc];
    u8 mq[0x20];
    void *msgs[0x20];
    u32 a;
    u32 f3178;
    u32 f317c;
    u32 f3180;
    u32 f3184;
    u8 f3188;
    u8 f3189;
    u8 f318a;
} UnkStruct_02043520;

extern s32 sNetMessageCount;
BOOL OS_SendMessage(void *mq, void *msg, s32 flags);
void OS_WakeupThread(void *q);
void NetHeap_Free(void *heap, void *p);

BOOL NetLink_PostMessage(UnkStruct_02043520 *o, void *msg, s32 max)
{
    s32 n = 0;
    while (!OS_SendMessage(o->mq, msg, 0)) {
        n++;
        if (max >= 0 && n > max) {
            sNetMessageCount--;
            NetHeap_Free(o->f8, msg);
            return FALSE;
        }
        if (o->f3189 != 0 && o->f318a == 0) {
            OS_WakeupThread(&o->f3178);
        }
    }
    return TRUE;
}

#pragma thumb reset

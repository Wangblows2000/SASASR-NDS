#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x3180];
    u32 f3180;
    u32 f3184;
    u8 f3188;
} UnkStruct_02043608;

void OS_SleepThread(void *q);
void OS_YieldThread(void);

void NetLink_WaitCallback(UnkStruct_02043608 *o, BOOL wait)
{
    while (o->f3188 == 0) {
        if (wait) {
            OS_SleepThread(&o->f3180);
        } else {
            OS_YieldThread();
        }
    }
    o->f3188 = 0;
}

#pragma thumb reset

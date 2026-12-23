#include <nitro/types.h>

typedef struct {
    u8 pad[0x54];
    void *volatile thread;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 wfailed;
void put_in_buffer(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 OS_IsThreadTerminated(void *p);
void OS_WakeupThreadDirect(void *p);

#pragma thumb on

void CPSi_RecvCallbackFunc(s32 a, s32 b, s32 c, s32 d) {
    put_in_buffer(a, b, c, d, 0, 0);
    if (wfailed.thread != NULL) {
        if (OS_IsThreadTerminated(wfailed.thread) == 0) {
            OS_WakeupThreadDirect(wfailed.thread);
        }
    }
}

#pragma thumb reset

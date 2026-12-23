#include <nitro/types.h>

#pragma thumb on

void OS_SleepThread(void *q);
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
void *StrmThread_PopCommand(void *list);
void ArcStrm_FillBuffers(void *n);
void FreeCommandBuffer(void *n);

void StrmThread_Proc(u8 *o) {
    for (;;) {
        OS_SleepThread(o + 0x10c0);
        for (;;) {
            void *n;
            OS_LockMutex(o + 0x10c8);
            n = StrmThread_PopCommand(o + 0x10e0);
            if (n == 0) {
                OS_UnlockMutex(o + 0x10c8);
                break;
            }
            ArcStrm_FillBuffers(n);
            FreeCommandBuffer(n);
            OS_UnlockMutex(o + 0x10c8);
        }
    }
}

#pragma thumb reset

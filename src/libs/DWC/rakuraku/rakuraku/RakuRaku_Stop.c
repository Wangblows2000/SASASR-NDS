// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void (*free)(void *p);  /* 0x0c */
    s32 x10;                /* 0x10 */
    u8 pad14[0x30 - 0x14];
    void *x30;              /* 0x30 */
    u8 pad34[4];
    s32 x38;                /* 0x38 */
    u8 pad3c[0x64 - 0x3c];
    s32 x64;                /* 0x64 */
    u8 pad68[0x74 - 0x68];
    s32 x74;                /* 0x74 */
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 sRakuRaku;
extern u8 sRakuRakuThread[];
void OS_Sleep(int ms);
BOOL OS_IsThreadTerminated(void *m);
void OS_WakeupThreadDirect(void *m);
void OS_JoinThread(void *m);
void RakuRaku_NotifyStatus(void);
s32 RakuRaku_StopWireless(void);

s32 RakuRaku_Stop(void) {
    if (sRakuRaku.x64 != 0) {
        s32 old = sRakuRaku.x38;
        sRakuRaku.x10 = 1;
        while (sRakuRaku.x38 >= 1 && sRakuRaku.x38 <= 5) {
            OS_Sleep(100);
        }
        OS_Sleep(500);
        while (!OS_IsThreadTerminated(sRakuRakuThread)) {
            OS_WakeupThreadDirect(sRakuRakuThread);
            OS_JoinThread(sRakuRakuThread);
        }
        if (sRakuRaku.x30 != NULL) {
            sRakuRaku.free(sRakuRaku.x30);
            sRakuRaku.x30 = NULL;
        }
        sRakuRaku.x64 = 0;
        if (old != sRakuRaku.x38) {
            RakuRaku_NotifyStatus();
        }
    }
    if (sRakuRaku.x74 > 0) {
        s32 r = RakuRaku_StopWireless();
        sRakuRaku.x74 = 0;
        return r;
    }
    return -10;
}

#pragma thumb reset

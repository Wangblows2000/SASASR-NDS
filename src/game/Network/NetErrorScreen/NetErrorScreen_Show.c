#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad1[0x53];
} UnkInfo_02041254;

extern u8 sNetErrorScreenEnabled;
extern u8 sNetErrorScreenNotShown;
typedef struct {
    u8 data[0xc];
} UnkEnt_02041254;

extern UnkEnt_02041254 kNetErrorScreens[][8];
/* declared const so its load may pass the stack-argument stores; probably a function-local
 * `static u8 *const stack = _Znam(0x1000);` with this word as its guard */
extern u32 sNetErrorStackGuard;
extern u8 *const sNetErrorStack;
extern u8 sNetErrorThread[];

void OS_GetOwnerInfo(UnkInfo_02041254 *);
u8 *_Znam(u32);
void NetErrorScreen_ThreadMain(void *);
void OS_CreateThread(void *, void (*)(void *), void *, void *, u32, u32);
void OS_WakeupThreadDirect(void *);
void OS_RescheduleThread(void);

void NetErrorScreen_Show(s32 idx) {
    UnkInfo_02041254 info;
    UnkEnt_02041254 *ent;
    if (sNetErrorScreenEnabled != 0 && sNetErrorScreenNotShown != 0) {
        sNetErrorScreenNotShown = 0;
        OS_GetOwnerInfo(&info);
        ent = &kNetErrorScreens[idx][info.f0];
        if (!(sNetErrorStackGuard & 1)) {
            *(u8 **)&sNetErrorStack = _Znam(0x1000);
            sNetErrorStackGuard |= 1;
        }
        OS_CreateThread(sNetErrorThread, NetErrorScreen_ThreadMain, ent, sNetErrorStack + 0x1000, 0x1000, 0);
        OS_WakeupThreadDirect(sNetErrorThread);
        OS_RescheduleThread();
    }
}

#pragma thumb reset

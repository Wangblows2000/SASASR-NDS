#include <nitro/types.h>

typedef struct { u8 pad[0xc]; u64 fire; } UnkStruct_020d7e5c;

u64 OS_GetTick(void);
void OSi_EnterTimerCallback(u32 idx, void (*func)(void), u32 arg);
void OSi_AlarmHandler(void);
u32 OS_EnableIrqMask(u32 mask);

#pragma thumb on

void OSi_SetTimer(UnkStruct_020d7e5c *alarm) {
    u64 now = OS_GetTick();
    s64 delta;
    u16 count = 0;
    *(volatile u16 *)0x04000106 = 0;
    delta = alarm->fire - now;
    OSi_EnterTimerCallback(1, OSi_AlarmHandler, 0);
    if (delta < 0) {
        count = 0xfffe;
    } else if (delta < 0x10000) {
        count = (u16)~delta;
    }
    *(volatile u16 *)0x04000104 = count;
    *(volatile u16 *)0x04000106 = 0xc1;
    OS_EnableIrqMask(0x10);
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 id;
    u16 pad;
} UnkArg_020c959c;

typedef struct {
    u8 pad0[0xc];
    u8 sub[0x34 - 0xc];
    void (*cb)(void *);
    void *arg;
    u8 pad3c[4];
} UnkTask_020c959c;

void CARDi_LockResource(u32 id, u32 mode);
void OS_InitEvent(UnkTask_020c959c *t);
void OS_CreateVAlarm(void *s);
void CARDi_TryLockCardCondition(void *);
void CARDi_PollLockCondition(UnkTask_020c959c *t);
void OS_WaitEventEx(UnkTask_020c959c *t, u32 a, u32 b, u32 c);

void CARD_LockRom(UnkArg_020c959c arg) {
    UnkTask_020c959c t;
    CARDi_LockResource(arg.id, 1);
    OS_InitEvent(&t);
    OS_CreateVAlarm(t.sub);
    t.cb = CARDi_TryLockCardCondition;
    t.arg = &arg;
    CARDi_PollLockCondition(&t);
    OS_WaitEventEx(&t, 1, 0, 1);
}

#pragma thumb reset

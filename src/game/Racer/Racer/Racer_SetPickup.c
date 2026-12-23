#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} Slot_020296b0;

typedef struct {
    u8 pad0[0x6a0];
    void *f6a0;
    u8 pad6a4[0x834 - 0x6a4];
    s32 f834;
    u8 pad838[0x878 - 0x838];
    s32 f878;
    u8 f87c;
    u8 pad87d[0x938 - 0x87d];
    s32 f938;
    u8 pad93c[0xc58 - 0x93c];
    u8 fc58;
    u8 padc59[3];
    Slot_020296b0 slots[2];
} UnkStruct_020296b0;

void AiController_OnPickupReceived(void *p, s32 m);

#pragma thumb on

void Racer_SetPickup(UnkStruct_020296b0 *p, s32 mode, BOOL force)
{
    if (p->f87c != 0 && mode != 0)
        return;
    if (p->f938 != 0 && !force)
        return;
    p->f938 = mode;
    p->f878 = 1;
    switch (mode) {
    case 0:
        p->f878 = 0;
        p->f87c = 0;
        break;
    case 2:
    case 6:
    case 8:
    case 12:
    case 14:
        p->fc58++;
        if (*(volatile u8 *)&p->fc58 >= 2)
            p->fc58 = 0;
        p->slots[p->fc58].a = 0;
        p->slots[p->fc58].b = 0;
        p->f878 = 3;
        break;
    }
    if (p->f834 == 1)
        AiController_OnPickupReceived(p->f6a0, mode);
}

#pragma thumb reset

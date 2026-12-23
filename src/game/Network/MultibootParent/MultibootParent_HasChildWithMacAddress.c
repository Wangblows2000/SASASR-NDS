#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[6];
    u8 mac[6];
    u8 padc[0x12];
} UnkEnt_02040e18;

typedef struct {
    u16 f0;
    u16 f2;
} UnkStruct_02040e18;

#define ENT(i) ((UnkEnt_02040e18 *)((u8 *)p + (i) * 0x1e))

BOOL MultibootParent_HasChildWithMacAddress(UnkStruct_02040e18 *p, const u8 *mac) {
    BOOL found = FALSE;
    u16 mask = p->f2;
    s32 i;
    for (i = 1; i < 2; i++) {
        if (mask & (1 << i)) {
            BOOL e5 = FALSE;
            BOOL e4 = FALSE;
            BOOL e3 = FALSE;
            BOOL e2 = FALSE;
            BOOL e1 = FALSE;
            if (mac[0] == ENT(i)->mac[0] && mac[1] == ENT(i)->mac[1]) {
                e1 = TRUE;
            }
            if (e1 && mac[2] == ENT(i)->mac[2]) {
                e2 = TRUE;
            }
            if (e2 && mac[3] == ENT(i)->mac[3]) {
                e3 = TRUE;
            }
            if (e3 && mac[4] == ENT(i)->mac[4]) {
                e4 = TRUE;
            }
            if (e4 && mac[5] == ENT(i)->mac[5]) {
                e5 = TRUE;
            }
            if (e5) {
                found = TRUE;
                break;
            }
        }
    }
    return found;
}

#pragma thumb reset

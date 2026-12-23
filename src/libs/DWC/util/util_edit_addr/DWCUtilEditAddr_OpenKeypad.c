#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;
BOOL DWCUtilFade_IsActive(s32 a);
void DWCUtilKeypad_Open(void);
void DWCUtilSound_PlaySe(s32 a);
BOOL DWCUtilEditAddr_IsOctetFull(s32 n);
void DWCUtilKeypad_SetEraseEnabled(s32 a);
void DWCUtilKeypad_SetTypeEnabled(s32 a);
void DWCUtilKeypad_SetNextEnabled(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilEditAddr_WaitKeypadOpen(void);

void DWCUtilEditAddr_OpenKeypad(void) {
    s32 z;
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    z = 0;
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilKeypad_Open();
    DWCUtilSound_PlaySe(0x14);
    if (sWork_util_edit_addr->f14 == 0) {
        DWCUtilKeypad_SetEraseEnabled(z);
        DWCUtilKeypad_SetNextEnabled(z);
    } else {
        if (DWCUtilEditAddr_IsOctetFull(0x1a)) {
            DWCUtilKeypad_SetTypeEnabled(z);
        }
        DWCUtilKeypad_SetNextEnabled(0);
    }
    DWCUtil_SetState(DWCUtilEditAddr_WaitKeypadOpen);
}

#pragma thumb reset

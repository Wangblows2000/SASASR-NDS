#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    u32 *f4;
    u8 ent[12];   /* 0x08 */
    u8 f14;         /* 0x14 */
    u8 f15;         /* 0x15 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;

s32 DWCUtilKeypad_GetPressedCode(void);
void DWCUtilKeypad_SetEraseEnabled(s32 a);
void DWCUtilKeypad_SetTypeEnabled(s32 a);
void DWCUtilKeypad_SetNextEnabled(s32 a);
void DWCUtilSound_PlaySe(s32 se);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void DWCUtil_SetState(void (*fn)(void));
void DWCUtilEditAddr_BeginClose(void);
BOOL DWCUtilEditAddr_IsAddressValid(void);
void DWCUtilEditAddr_SetCursorPosition(void);
void DWCUtilEditAddr_StripLeadingZeros(void);
void DWCUtilEditAddr_DrawDigits(void);
BOOL DWCUtilEditAddr_IsOctetFull(s32 n);

void DWCUtilEditAddr_HandleKey(void) {
    s32 key = DWCUtilKeypad_GetPressedCode();

    switch (key) {
    case 0:
        return;
    case 0x10:
        if (sWork_util_edit_addr->f14 == 0 && sWork_util_edit_addr->ent[2] == 0) {
            break;
        }
        DWCUtilSound_PlaySe(3);
        if (sWork_util_edit_addr->ent[sWork_util_edit_addr->f14 * 3 + 2] == 0) {
            sWork_util_edit_addr->f14--;
        }
        MI_CpuFill8(&sWork_util_edit_addr->ent[sWork_util_edit_addr->f14 * 3], 0, 3);
        if (sWork_util_edit_addr->f14 == 0 && sWork_util_edit_addr->ent[2] == 0) {
            DWCUtilKeypad_SetEraseEnabled(0);
        }
        DWCUtilKeypad_SetTypeEnabled(1);
        DWCUtilKeypad_SetNextEnabled(0);
        break;
    case 0x11:
        if (sWork_util_edit_addr->f14 < 3 && sWork_util_edit_addr->ent[sWork_util_edit_addr->f14 * 3 + 2] != 0) {
            DWCUtilSound_PlaySe(1);
            sWork_util_edit_addr->f14++;
            DWCUtilKeypad_SetNextEnabled(0);
        }
        break;
    case 0x12:
        sWork_util_edit_addr->f15 = 0;
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState(DWCUtilEditAddr_BeginClose);
        return;
    case 0x13:
        if (DWCUtilEditAddr_IsAddressValid()) {
            DWCUtilSound_PlaySe(6);
            sWork_util_edit_addr->f15 = 1;
        } else {
            sWork_util_edit_addr->f15 = 2;
            DWCUtilSound_PlaySe(9);
        }
        sWork_util_edit_addr->f14 = 3;
        *sWork_util_edit_addr->f4 = (*sWork_util_edit_addr->f4 & 0xc1fffcff) | 0x200;
        DWCUtilEditAddr_SetCursorPosition();
        DWCUtilEditAddr_StripLeadingZeros();
        DWCUtil_SetState(DWCUtilEditAddr_BeginClose);
        return;
    default:
        if (sWork_util_edit_addr->f14 == 3 && DWCUtilEditAddr_IsOctetFull(0x1a)) {
            break;
        }
        DWCUtilSound_PlaySe(1);
        {
            u8 *e = sWork_util_edit_addr->ent;
            s32 n = sWork_util_edit_addr->f14 * 3;
            if (e[(u32)(n + 2)] == 0) {
                e[(u32)(n + 2)] = key;
            } else if (e[(u32)(n + 1)] == 0) {
                e[(u32)(n + 1)] = e[(u32)(n + 2)];
                e[(u32)(n + 2)] = key;
                if (DWCUtilEditAddr_IsOctetFull(0x1a) && sWork_util_edit_addr->f14 < 3) {
                    sWork_util_edit_addr->f14++;
                }
            } else {
                e[n] = e[(u32)(n + 1)];
                e[(u32)(n + 1)] = e[(u32)(n + 2)];
                e[(u32)(n + 2)] = key;
                if (sWork_util_edit_addr->f14 < 3) {
                    sWork_util_edit_addr->f14++;
                }
            }
        }
        DWCUtilKeypad_SetEraseEnabled(1);
        if (sWork_util_edit_addr->f14 < 3) {
            DWCUtilKeypad_SetNextEnabled(1);
        } else {
            DWCUtilKeypad_SetNextEnabled(0);
        }
        if (sWork_util_edit_addr->f14 == 3 && DWCUtilEditAddr_IsOctetFull(0x1a)) {
            DWCUtilKeypad_SetTypeEnabled(0);
        }
        break;
    }
    DWCUtilEditAddr_DrawDigits();
    DWCUtilEditAddr_SetCursorPosition();
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xd];   /* 0x08 */
    u8 f15;         /* 0x15 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;
u8 DWCUtilMessageBox_GetResult(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Close(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilEditAddr_WaitConfirmClosed(void);

void DWCUtilEditAddr_WaitConfirmResult(void) {
    s32 a;
    sWork_util_edit_addr->f15 = DWCUtilMessageBox_GetResult();
    switch (sWork_util_edit_addr->f15) {
    case 0:
        a = 7;
        break;
    case 1:
        a = 0xe;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(a);
    DWCUtilMessageBox_Close();
    DWCUtil_SetState(DWCUtilEditAddr_WaitConfirmClosed);
}

#pragma thumb reset

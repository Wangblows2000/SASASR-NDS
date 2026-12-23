#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0x21];  /* 0x08 */
    u8 f29;         /* 0x29 */
    u8 f2a;         /* 0x2a */
} UnkObj_02120300;

extern UnkObj_02120300 *sWork_util_edit_text;
u8 DWCUtilMessageBox_GetResult(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Close(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilEditText_WaitConfirmClosed(void);

void DWCUtilEditText_WaitConfirmResult(void) {
    s32 a;
    sWork_util_edit_text->f2a = DWCUtilMessageBox_GetResult();
    switch (sWork_util_edit_text->f2a) {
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
    DWCUtil_SetState(DWCUtilEditText_WaitConfirmClosed);
}

#pragma thumb reset

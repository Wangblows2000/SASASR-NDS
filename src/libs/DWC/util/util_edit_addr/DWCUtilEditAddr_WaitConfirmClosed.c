#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xd];   /* 0x08 */
    u8 f15;         /* 0x15 */
} UnkObj_02120304;

typedef struct {
    void (*fn[5])(u8 *);
} UnkTab_0210de98;

extern UnkObj_02120304 *sWork_util_edit_addr;
extern UnkTab_0210de98 kSetters_util_edit_addr;
BOOL DWCUtilMessageBox_IsOpen(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtil_GetSceneArgs(s32 *out, s32 a);
void DWCUtilEditAddr_OpenKeypad(void);
void DWCUtilEditAddr_Exit(void);

void DWCUtilEditAddr_WaitConfirmClosed(void) {
    UnkTab_0210de98 tab = kSetters_util_edit_addr;
    s32 idx;
    if (DWCUtilMessageBox_IsOpen() == 0) {
        if (sWork_util_edit_addr->f15 == 0) {
            *sWork_util_edit_addr->oam &= 0xc1fffcff;
            DWCUtil_SetState(DWCUtilEditAddr_OpenKeypad);
            return;
        }
        DWCUtil_GetSceneArgs(&idx, 0);
        tab.fn[idx](sWork_util_edit_addr->text);
        DWCUtil_SetState(DWCUtilEditAddr_Exit);
    }
}

#pragma thumb reset

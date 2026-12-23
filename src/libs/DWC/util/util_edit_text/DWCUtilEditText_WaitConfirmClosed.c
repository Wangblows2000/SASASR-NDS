#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0x21];  /* 0x08 */
    u8 f29;         /* 0x29 */
    u8 f2a;         /* 0x2a */
} UnkObj_02120300;

typedef struct {
    void (*fn[2])(u8 *);
} UnkTab_0210de0c;

extern UnkObj_02120300 *sWork_util_edit_text;
extern UnkTab_0210de0c kSetters_util_edit_text;
BOOL DWCUtilMessageBox_IsOpen(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtil_GetSceneArgs(s32 *out, s32 a);
void DWCUtilEditText_OpenKeyboard(void);
void DWCUtilEditText_Exit(void);

void DWCUtilEditText_WaitConfirmClosed(void) {
    UnkTab_0210de0c tab = kSetters_util_edit_text;
    s32 idx;
    if (DWCUtilMessageBox_IsOpen() == 0) {
        if (sWork_util_edit_text->f2a == 0) {
            *sWork_util_edit_text->oam &= 0xc1fffcff;
            DWCUtil_SetState(DWCUtilEditText_OpenKeyboard);
            return;
        }
        DWCUtil_GetSceneArgs(&idx, 0);
        tab.fn[idx](sWork_util_edit_text->text);
        DWCUtil_SetState(DWCUtilEditText_Exit);
    }
}

#pragma thumb reset

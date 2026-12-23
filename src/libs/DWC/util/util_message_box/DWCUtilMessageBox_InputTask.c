#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1b];
    s8 f1b;
    u8 f1c;
} UnkStruct_0208a148;

typedef struct {
    u8 v[4];
} UnkPos_0208a148;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkRect_0208a148;

extern UnkStruct_0208a148 *sWork_util_message_box;
extern u8 kButtonCounts_util_message_box[];
extern UnkPos_0208a148 kButtonPositions_util_message_box[][2];
extern u8 kButtonSlots_util_message_box[][2];
extern UnkPos_0208a148 kButtonSizes_util_message_box[];
extern s8 kKeyResults_util_message_box[][2];
extern s8 data_020fde2b[][2];

void DWCUtilRect_SetPosSize(UnkPos_0208a148 *pos, UnkPos_0208a148 *size, UnkRect_0208a148 *r);
BOOL DWCUtilInput_IsTouchPressed(UnkRect_0208a148 *r);
BOOL DWCUtilInput_IsKeyPressed(s32 a);
void DWCUtilMessageBox_HighlightButton(void);

void DWCUtilMessageBox_InputTask(void) {
    s32 k;
    s32 i;
    UnkRect_0208a148 r;

    for (k = 0; k < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; k++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_message_box[sWork_util_message_box->f1c][kButtonSlots_util_message_box[sWork_util_message_box->f1c][k]],
                      &kButtonSizes_util_message_box[sWork_util_message_box->f1c], &r);
        if (DWCUtilInput_IsTouchPressed(&r)) {
            sWork_util_message_box->f1b = k;
            break;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        sWork_util_message_box->f1b = kKeyResults_util_message_box[sWork_util_message_box->f1c][0];
    }
    if (DWCUtilInput_IsKeyPressed(2)) {
        sWork_util_message_box->f1b = data_020fde2b[sWork_util_message_box->f1c][0];
    }
    for (i = 0; i < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; i++) {
        if (i == sWork_util_message_box->f1b) {
            DWCUtilMessageBox_HighlightButton();
            return;
        }
    }
    sWork_util_message_box->f1b = -1;
}

#pragma thumb reset

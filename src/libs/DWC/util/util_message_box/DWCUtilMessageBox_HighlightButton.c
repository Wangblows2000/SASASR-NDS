#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad;
} UnkHalf_w29;

extern u8 kButtonCells_util_message_box[][2];
extern u8 kButtonSlots_util_message_box[][2];
extern UnkHalf_w29 kButtonPositions_util_message_box[][2];
extern UnkHalf_w29 data_020fde9c[][2];
u32 DWCUtilObj_GetOam(u32 h, s32 a);
void DWCUtilCell_CopyToOam(s32 a, s32 b, u32 c);
void DWCUtilObj_SetPosition(u32 h, s32 a, s32 b, s32 c);
void DWCUtilObj_SetPriority(u32 h, s32 a, s32 b);

void DWCUtilMessageBox_HighlightButton(s32 i) {
    s32 k;
    DWCUtilCell_CopyToOam(0, kButtonCells_util_message_box[sWork_util_message_box->f1c][i] + 1, DWCUtilObj_GetOam(sWork_util_message_box->f8[i], 0));
    k = kButtonSlots_util_message_box[sWork_util_message_box->f1c][i];
    DWCUtilObj_SetPosition(sWork_util_message_box->f8[i], -1, kButtonPositions_util_message_box[sWork_util_message_box->f1c][k].v,
                  data_020fde9c[sWork_util_message_box->f1c][k].v);
    DWCUtilObj_SetPriority(sWork_util_message_box->f8[i], -1, 0);
}

#pragma thumb reset

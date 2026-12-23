#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
    void *f8[5];
    u8 f1c;
} UnkStruct_0208a254;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0208a254;

typedef struct {
    u16 v;
    u16 pad;
} UnkVal_0208a254;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkRect_0208a254;

extern UnkStruct_0208a254 *sWork_util_message_box;
extern UnkPos_0208a254 kBoxPositions_util_message_box[];
extern u8 kButtonCounts_util_message_box[];
extern UnkPos_0208a254 kButtonPositions_util_message_box[][2];
extern u8 kButtonSlots_util_message_box[][2];
extern UnkVal_0208a254 data_020fde84[];
extern const UnkVal_0208a254 kBoxSizes_util_message_box[];

void DWCUtilObj_SetPosition(void *p, s32 a, s32 x, s32 y);
void DWCUtilMessageBox_ClipObject(void *p, s32 y);
void DWCUtilRect_Set(s32 x0, s32 y0, s32 x1, s32 y1, UnkRect_0208a254 *r);
void DWCUtilGx_SetWindowRect(s32 a, s32 b, UnkRect_0208a254 *r);

void DWCUtilMessageBox_SetY(s32 y) {
    s32 k;
    UnkPos_0208a254 *pos;
    s32 v;
    s32 a;
    UnkRect_0208a254 r;

    DWCUtilObj_SetPosition(sWork_util_message_box->f0, -1, kBoxPositions_util_message_box[sWork_util_message_box->f1c].x, y);
    DWCUtilObj_SetPosition(sWork_util_message_box->f4, -1, kBoxPositions_util_message_box[sWork_util_message_box->f1c].x + 8, y + 8);
    DWCUtilMessageBox_ClipObject(sWork_util_message_box->f0, y);
    DWCUtilMessageBox_ClipObject(sWork_util_message_box->f4, y);
    for (k = 0; k < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; k++) {
        pos = &kButtonPositions_util_message_box[sWork_util_message_box->f1c][kButtonSlots_util_message_box[sWork_util_message_box->f1c][k]];
        DWCUtilObj_SetPosition(sWork_util_message_box->f8[k], -1, pos->x, y + pos->y - kBoxPositions_util_message_box[sWork_util_message_box->f1c].y);
        DWCUtilMessageBox_ClipObject(sWork_util_message_box->f8[k], y);
    }
    v = (u8)y;
    if (v >= 0xc0) {
        a = 0;
        v = 0;
    } else {
        a = v + data_020fde84[sWork_util_message_box->f1c].v;
    }
    if (a > 0xc0) {
        a = 0xc0;
    }
    DWCUtilRect_Set(kBoxPositions_util_message_box[sWork_util_message_box->f1c].x, v,
                  kBoxPositions_util_message_box[sWork_util_message_box->f1c].x + kBoxSizes_util_message_box[sWork_util_message_box->f1c].v, a, &r);
    DWCUtilGx_SetWindowRect(0, 0, &r);
}

#pragma thumb reset

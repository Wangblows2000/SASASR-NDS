#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} UnkTp_0208d7d0;

typedef struct {
    UnkTp_0208d7d0 buf[5];  /* 0x00 */
    u16 x;                  /* 0x28 */
    u16 y;                  /* 0x2a */
    u16 px;                 /* 0x2c */
    u16 py;                 /* 0x2e */
    u8 pad30[8];
    u8 touch : 1;           /* 0x38 */
    u8 trig : 1;
    u8 rep : 1;
    u8 rel : 1;
} UnkTpState_0208d7d0;

typedef struct {
    u8 f0;
    u8 cnt;
    u8 pad[2];
    UnkTpState_0208d7d0 *st;
} UnkStruct_021203a8;

extern UnkStruct_021203a8 sInput_util_input;

s32 TP_GetLatestIndexInAuto(void);
void TP_GetCalibratedPoint(UnkTp_0208d7d0 *out, UnkTp_0208d7d0 *in);
void DWCUtilRect_SetPoint(u16 x, u16 y, u16 *dst);
s32 FX_ModS32(s32 a, s32 b);

void DWCUtilInput_UpdateTouch(void) {
    UnkTp_0208d7d0 tp;
    BOOL prev;
    s32 i;
    u8 touched;
    s32 idx;
    UnkTpState_0208d7d0 *st;
    u8 c;

    prev = sInput_util_input.st->touch ? 1 : 0;
    touched = 0;
    idx = TP_GetLatestIndexInAuto();
    st = sInput_util_input.st;
    st->px = st->x;
    st->py = st->y;
    for (i = 0; i < 4; i++, idx = FX_ModS32(idx + 4, 5)) {
        if (sInput_util_input.st->buf[idx].touch == 1 && sInput_util_input.st->buf[idx].validity == 0) {
            touched = 1;
            TP_GetCalibratedPoint(&tp, &sInput_util_input.st->buf[idx]);
            DWCUtilRect_SetPoint(tp.x, tp.y, &sInput_util_input.st->x);
            break;
        }
    }
    sInput_util_input.st->trig = (u8)(touched & (touched ^ prev));
    sInput_util_input.st->rel = (u8)((touched ^ prev) & prev);
    sInput_util_input.st->touch = touched;
    sInput_util_input.st->rep = sInput_util_input.st->trig;
    if (!touched) {
        sInput_util_input.cnt = 0;
        return;
    }
    sInput_util_input.cnt++;
    c = *(volatile u8 *)&sInput_util_input.cnt;
    if (c == 40) {
        sInput_util_input.st->rep = 1;
    } else if (c == 47) {
        sInput_util_input.st->rep = 1;
        sInput_util_input.cnt = 40;
    }
}

#pragma thumb reset

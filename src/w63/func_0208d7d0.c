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

extern UnkStruct_021203a8 data_021203a8;

s32 func_020d9fa0(void);
void func_020da130(UnkTp_0208d7d0 *out, UnkTp_0208d7d0 *in);
void func_0208d308(u16 x, u16 y, u16 *dst);
s32 func_020cda84(s32 a, s32 b);

void func_0208d7d0(void) {
    UnkTp_0208d7d0 tp;
    BOOL prev;
    s32 i;
    u8 touched;
    s32 idx;
    UnkTpState_0208d7d0 *st;
    u8 c;

    prev = data_021203a8.st->touch ? 1 : 0;
    touched = 0;
    idx = func_020d9fa0();
    st = data_021203a8.st;
    st->px = st->x;
    st->py = st->y;
    for (i = 0; i < 4; i++, idx = func_020cda84(idx + 4, 5)) {
        if (data_021203a8.st->buf[idx].touch == 1 && data_021203a8.st->buf[idx].validity == 0) {
            touched = 1;
            func_020da130(&tp, &data_021203a8.st->buf[idx]);
            func_0208d308(tp.x, tp.y, &data_021203a8.st->x);
            break;
        }
    }
    data_021203a8.st->trig = (u8)(touched & (touched ^ prev));
    data_021203a8.st->rel = (u8)((touched ^ prev) & prev);
    data_021203a8.st->touch = touched;
    data_021203a8.st->rep = data_021203a8.st->trig;
    if (!touched) {
        data_021203a8.cnt = 0;
        return;
    }
    data_021203a8.cnt++;
    c = *(volatile u8 *)&data_021203a8.cnt;
    if (c == 40) {
        data_021203a8.st->rep = 1;
    } else if (c == 47) {
        data_021203a8.st->rep = 1;
        data_021203a8.cnt = 40;
    }
}

#pragma thumb reset

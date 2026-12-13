#include <nitro/types.h>

typedef struct {
    u32 _0;
    u32 _4;
    u32 cur;      /* 0x08 */
    u32 curLen;   /* 0x0c */
    u32 _10;
    u32 _14;
    s32 wr;       /* 0x18 */
    s32 count;    /* 0x1c */
    s32 total;    /* 0x20 */
} UnkStruct_020d94a4;

extern UnkStruct_020d94a4 data_02129b64;
extern u32 data_02129b88[];
extern u8 data_02129e40[];
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d937c(u32 wait);
void func_020d752c(void *p, u32 size);
s32 func_020d88dc(u32 cmd, u32 data, u32 x);
void func_020d9700(void);

#pragma thumb on
BOOL func_020d94a4(u32 flags) {
    UnkStruct_020d94a4 *st;
    u32 e = func_020d83fc();

    st = &data_02129b64;

    if (st->cur == 0) {
        func_020d8410(e);
        return TRUE;
    }
    if (st->count >= 8) {
        if (!(flags & 1)) {
            func_020d8410(e);
            return FALSE;
        }
        do {
            func_020d937c(1);
        } while (st->count >= 8);
        if (st->cur == 0) {
            func_020d8410(e);
            return TRUE;
        }
    }
    func_020d752c(data_02129e40, 0x1800);
    if (func_020d88dc(7, st->cur, 0) < 0) {
        if (!(flags & 1)) {
            func_020d8410(e);
            return FALSE;
        }
        while (st->count >= 8 || func_020d88dc(7, st->cur, 0) < 0) {
            func_020d8410(e);
            func_020d937c(0);
            e = func_020d83fc();
            func_020d752c(data_02129e40, 0x1800);
            if (st->cur == 0) {
                func_020d8410(e);
                return TRUE;
            }
        }
    }
    data_02129b88[st->wr] = st->cur;
    if (++st->wr > 8) {
        st->wr = 0;
    }
    st->cur = 0;
    st->curLen = 0;
    st->count++;
    st->total++;
    func_020d8410(e);
    if (flags & 2) {
        func_020d9700();
    }
    return TRUE;
}
#pragma thumb reset

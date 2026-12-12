#include <nitro/types.h>
#include "w34/gbuf.h"
#include "w33/darr.h"

#pragma thumb on

extern char data_0210fbe8[];
extern char data_0210fbec[];

typedef struct UnkForm_020a1d24 {
    u8 pad0[0xc];
    s32 unkC;           /* 0x0c */
    s32 unk10;          /* 0x10 */
    s32 unk14;          /* 0x14 */
} UnkForm_020a1d24;

typedef struct UnkParts_020a1d24 {
    W33Arr *list;       /* 0x00 */
    s32 idx;            /* 0x04 */
} UnkParts_020a1d24;

typedef struct UnkStruct_020a1d24 {
    u8 pad0[0x54];
    W34GBuf buf54;              /* 0x054 */
    W34GBuf buf78;              /* 0x078 */
    u8 pad9C[0x160 - 0x9c];
    UnkForm_020a1d24 *form;     /* 0x160 */
    UnkParts_020a1d24 parts;    /* 0x164 */
    u8 pad16C[0x17c - 0x16c];
    s32 unk17C;                 /* 0x17c */
    u8 pad180[0x194 - 0x180];
    s32 unk194;                 /* 0x194 */
} UnkStruct_020a1d24;

s32 func_020e378c(const char *s);
s32 func_0209f230(UnkStruct_020a1d24 *c, const char *s, s32 n);
BOOL func_0209ee60(UnkStruct_020a1d24 *c);
void func_0209ee4c(W34GBuf *b);
BOOL func_0209ec58(W34GBuf *b, const char *s, s32 n);
s32 func_020a1858(void *item, UnkStruct_020a1d24 *c, BOOL first, BOOL last);

s32 func_020a1d24(UnkStruct_020a1d24 *c) {
    UnkParts_020a1d24 *parts = &c->parts;
    s32 count = func_0209ae5c(parts->list);
    s32 r;
    const char *s;
    void *item;
    s32 i;
    BOOL first;
    BOOL last;
    if (c->buf54.pos < c->buf54.len) {
        if (!func_0209ee60(c)) {
            return 0;
        }
        if (c->buf54.pos < c->buf54.len) {
            return 2;
        }
        func_0209ee4c(&c->buf54);
        if (c->unk17C != 0) {
            return 3;
        }
        if (c->parts.idx == count) {
            return 1;
        }
    }
    if (c->unk17C != 0) {
        if (c->form->unkC != 0 || c->form->unk10 != 0) {
            s = data_0210fbe8;
            r = func_0209f230(c, s, func_020e378c(s));
            if (r == 0) {
                return 0;
            }
            if (r == 2) {
                return 2;
            }
            if (c->unk17C == 1) {
                return 3;
            }
        } else {
            c->unk17C = 0;
        }
    }
    for (; parts->idx < count; parts->idx++) {
        item = func_0209ae60(parts->list, parts->idx);
        i = parts->idx;
        last = i == func_0209ae5c(parts->list) - 1;
        first = i == 0;
        r = func_020a1858(item, c, first, last);
        if (r == 0) {
            return 0;
        }
        if (r == 2) {
            return 2;
        }
    }
    if (c->unk194 != 0 && c->buf78.len > 0) {
        if (!func_0209ec58(&c->buf54, c->buf78.data, c->buf78.len)) {
            return 0;
        }
        func_0209ee4c(&c->buf78);
    }
    if (c->form->unkC != 0 && c->form->unk14 == 0) {
        s = data_0210fbec;
        if (!func_0209f230(c, s, func_020e378c(s))) {
            return 0;
        }
    }
    if (c->buf54.pos < c->buf54.len) {
        return 2;
    }
    return 1;
}

#pragma thumb reset

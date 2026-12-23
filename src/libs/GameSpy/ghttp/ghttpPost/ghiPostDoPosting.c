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

s32 strlen(const char *s);
s32 ghiTrySendThenBuffer(UnkStruct_020a1d24 *c, const char *s, s32 n);
BOOL ghiSendBufferedData(UnkStruct_020a1d24 *c);
void ghiResetBuffer(W34GBuf *b);
BOOL ghiEncryptDataToBuffer(W34GBuf *b, const char *s, s32 n);
s32 ghiPostStateDoPosting(void *item, UnkStruct_020a1d24 *c, BOOL first, BOOL last);

s32 ghiPostDoPosting(UnkStruct_020a1d24 *c) {
    UnkParts_020a1d24 *parts = &c->parts;
    s32 count = ArrayLength(parts->list);
    s32 r;
    const char *s;
    void *item;
    s32 i;
    BOOL first;
    BOOL last;
    if (c->buf54.pos < c->buf54.len) {
        if (!ghiSendBufferedData(c)) {
            return 0;
        }
        if (c->buf54.pos < c->buf54.len) {
            return 2;
        }
        ghiResetBuffer(&c->buf54);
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
            r = ghiTrySendThenBuffer(c, s, strlen(s));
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
        item = ArrayNth(parts->list, parts->idx);
        i = parts->idx;
        last = i == ArrayLength(parts->list) - 1;
        first = i == 0;
        r = ghiPostStateDoPosting(item, c, first, last);
        if (r == 0) {
            return 0;
        }
        if (r == 2) {
            return 2;
        }
    }
    if (c->unk194 != 0 && c->buf78.len > 0) {
        if (!ghiEncryptDataToBuffer(&c->buf54, c->buf78.data, c->buf78.len)) {
            return 0;
        }
        ghiResetBuffer(&c->buf78);
    }
    if (c->form->unkC != 0 && c->form->unk14 == 0) {
        s = data_0210fbec;
        if (!ghiTrySendThenBuffer(c, s, strlen(s))) {
            return 0;
        }
    }
    if (c->buf54.pos < c->buf54.len) {
        return 2;
    }
    return 1;
}

#pragma thumb reset

#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

typedef struct UnkItem_020a1524 {
    u8 pad0[8];
    void *data;         /* 0x08 */
} UnkItem_020a1524;

typedef struct UnkForm_020a1524 {
    u8 pad0[0x14];
    s32 unk14;          /* 0x14 */
} UnkForm_020a1524;

typedef struct UnkStruct_020a1524 {
    u8 pad0[0x54];
    W34GBuf buf54;              /* 0x054 */
    W34GBuf buf78;              /* 0x078 */
    u8 pad9C[0x160 - 0x9c];
    UnkForm_020a1524 *form;     /* 0x160 */
    u8 pad164[0x194 - 0x164];
    s32 unk194;                 /* 0x194 */
} UnkStruct_020a1524;

char *gsXmlWriterGetData(void *d);
s32 gsXmlWriterGetDataLength(void *d);
BOOL ghiAppendDataToBuffer(W34GBuf *b, const char *s, s32 n);
BOOL ghiEncryptDataToBuffer(W34GBuf *b, const char *s, s32 n);
BOOL ghiTrySendThenBuffer(UnkStruct_020a1524 *c, const char *s, s32 n);
BOOL ghiSendBufferedData(UnkStruct_020a1524 *c);
void ghiResetBuffer(W34GBuf *b);

static inline BOOL W1(UnkStruct_020a1524 *c, void *data, char *pad, s32 padLen) {
    if (!ghiTrySendThenBuffer(c, gsXmlWriterGetData(data), gsXmlWriterGetDataLength(data))) {
        return FALSE;
    }
    if (!ghiTrySendThenBuffer(c, pad, padLen)) {
        return FALSE;
    }
    return TRUE;
}
static inline BOOL W2(UnkStruct_020a1524 *c, const char *s, s32 n) {
    if (!ghiTrySendThenBuffer(c, s, n)) {
        return FALSE;
    }
    return TRUE;
}
BOOL ghiPostXmlStateDoPosting(UnkItem_020a1524 **pitem, UnkStruct_020a1524 *c) {
    void *data = (*pitem)->data;
    char pad[3] = {0, 0, 0};
    s32 padLen = 0;
    if (c->form->unk14 != 0) {
        padLen = 4 - gsXmlWriterGetDataLength(data) % 4;
        if (padLen == 4) {
            padLen = 0;
        }
    }
    if (c->unk194 == 0) {
        return W1(c, data, pad, padLen);
    }
    if (!ghiAppendDataToBuffer(&c->buf78, gsXmlWriterGetData(data), gsXmlWriterGetDataLength(data)) ||
        !ghiAppendDataToBuffer(&c->buf78, pad, padLen) ||
        !ghiEncryptDataToBuffer(&c->buf54, c->buf78.data, c->buf78.len)) {
        return FALSE;
    }
    ghiResetBuffer(&c->buf78);
    if (!ghiSendBufferedData(c)) {
        return FALSE;
    }
    if (c->buf54.pos == c->buf54.len) {
        ghiResetBuffer(&c->buf54);
    }
    return TRUE;
}

#pragma thumb reset

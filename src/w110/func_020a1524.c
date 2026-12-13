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

char *func_0209eaa0(void *d);
s32 func_0209eaa4(void *d);
BOOL func_0209ebc0(W34GBuf *b, const char *s, s32 n);
BOOL func_0209ec58(W34GBuf *b, const char *s, s32 n);
BOOL func_0209f230(UnkStruct_020a1524 *c, const char *s, s32 n);
BOOL func_0209ee60(UnkStruct_020a1524 *c);
void func_0209ee4c(W34GBuf *b);

static inline BOOL W1(UnkStruct_020a1524 *c, void *data, char *pad, s32 padLen) {
    if (!func_0209f230(c, func_0209eaa0(data), func_0209eaa4(data))) {
        return FALSE;
    }
    if (!func_0209f230(c, pad, padLen)) {
        return FALSE;
    }
    return TRUE;
}
static inline BOOL W2(UnkStruct_020a1524 *c, const char *s, s32 n) {
    if (!func_0209f230(c, s, n)) {
        return FALSE;
    }
    return TRUE;
}
BOOL func_020a1524(UnkItem_020a1524 **pitem, UnkStruct_020a1524 *c) {
    void *data = (*pitem)->data;
    char pad[3] = {0, 0, 0};
    s32 padLen = 0;
    if (c->form->unk14 != 0) {
        padLen = 4 - func_0209eaa4(data) % 4;
        if (padLen == 4) {
            padLen = 0;
        }
    }
    if (c->unk194 == 0) {
        return W1(c, data, pad, padLen);
    }
    if (!func_0209ebc0(&c->buf78, func_0209eaa0(data), func_0209eaa4(data)) ||
        !func_0209ebc0(&c->buf78, pad, padLen) ||
        !func_0209ec58(&c->buf54, c->buf78.data, c->buf78.len)) {
        return FALSE;
    }
    func_0209ee4c(&c->buf78);
    if (!func_0209ee60(c)) {
        return FALSE;
    }
    if (c->buf54.pos == c->buf54.len) {
        func_0209ee4c(&c->buf54);
    }
    return TRUE;
}

#pragma thumb reset

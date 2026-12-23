#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

typedef struct {
    char c[4];
} UnkHex_020a140c;

extern UnkHex_020a140c data_020fdfc4;
extern char data_0210f9c4[];
extern char data_0210faf0[];

typedef struct UnkItem_020a140c {
    u8 pad0[8];
    const char *value;  /* 0x08 */
    s32 unkC;           /* 0x0c */
    s32 unk10;          /* 0x10 */
} UnkItem_020a140c;

typedef struct UnkForm_020a140c {
    u8 pad0[0xc];
    s32 unkC;           /* 0x0c */
    s32 unk10;          /* 0x10 */
} UnkForm_020a140c;

typedef struct UnkStruct_020a140c {
    u8 pad0[0x54];
    W34GBuf buf54;              /* 0x054 */
    W34GBuf buf78;              /* 0x078 */
    u8 pad9C[0x160 - 0x9c];
    UnkForm_020a140c *form;     /* 0x160 */
    u8 pad164[0x194 - 0x164];
    s32 unk194;                 /* 0x194 */
} UnkStruct_020a140c;

char *func_020e3954(const char *s, s32 c);
BOOL func_0209edb8(W34GBuf *b, s32 c);
BOOL func_0209ebc0(W34GBuf *b, const char *s, s32 n);
BOOL func_0209f230(UnkStruct_020a140c *c, const char *s, s32 n);
BOOL func_0209ee60(UnkStruct_020a140c *c);
void func_0209ee4c(W34GBuf *b);

BOOL func_020a140c(UnkItem_020a140c **pitem, UnkStruct_020a140c *c) {
    UnkItem_020a140c *it = *pitem;
    const char *s;
    UnkHex_020a140c hex;
    W34GBuf *buf;
    s32 i;
    s32 ch;
    if (it->unkC == 0) {
        return TRUE;
    }
    if (c->form->unkC == 0 && c->form->unk10 == 0 && it->unk10 != 0) {
        s = it->value;
        hex = data_020fdfc4;
        if (c->unk194 == 0) {
            buf = &c->buf54;
        } else {
            buf = &c->buf78;
        }
        for (i = 0; (ch = s[i]) != 0; i++) {
            if (func_020e3954(data_0210f9c4, ch)) {
                func_0209edb8(buf, ch);
            } else if (ch == ' ') {
                func_0209edb8(buf, '+');
            } else {
                hex.c[1] = data_0210faf0[ch / 16];
                hex.c[2] = data_0210faf0[ch % 16];
                func_0209ebc0(buf, hex.c, 3);
            }
        }
    } else {
        switch (func_0209f230(c, it->value, it->unkC)) {
        case 0:
            return FALSE;
        default:
            return TRUE;
        }
    }
    if (c->unk194 == 0) {
        if (!func_0209ee60(c)) {
            return FALSE;
        }
        if (c->buf54.pos == c->buf54.len) {
            func_0209ee4c(&c->buf54);
        }
        return TRUE;
    }
    return TRUE;
}

#pragma thumb reset

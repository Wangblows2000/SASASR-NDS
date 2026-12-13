// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

#define SWAP16(x) ((u16)((u8)((u16)(x) >> 8) | (((u16)(x) << 8) & 0xff00)))

u8 *func_02079880(u8 *pkt, s32 *type, s32 *len);
u16 *func_020798f0(u8 **cur, u8 *end, s32 *type, s32 *len);

BOOL func_02079ac0(u8 *pkt, BOOL *out) {
    s32 type;
    s32 len;
    s32 otype;
    s32 olen;
    u8 *cur;
    s32 b;
    u8 *body;
    u16 a;
    s32 c;
    u16 *opt;
    u8 *end;

    body = func_02079880(pkt, &type, &len);
    a = 0;
    c = 0;
    cur = body;
    b = 0;
    if (body == NULL) {
        return FALSE;
    }
    if (type != 1) {
        return FALSE;
    }
    end = body + len;
    cur += 8;
    while ((opt = func_020798f0(&cur, end, &otype, &olen)) != NULL) {
        switch (otype) {
        case 1:
            a = SWAP16(*opt);
            break;
        case 2:
            b = SWAP16(*opt);
            break;
        case 5:
            c = SWAP16(*opt);
            break;
        }
    }
    if (a != 1 || b != 1) {
        return FALSE;
    }
    if (c >= 1) {
        *out = TRUE;
    } else {
        *out = FALSE;
    }
    return TRUE;
}

#pragma thumb reset

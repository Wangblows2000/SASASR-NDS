#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 year; u32 month; u32 day; u32 week; } UnkStruct_RTCDate;

typedef struct UnkStruct_020bd1b0 {
    u8 pad0[0x455];
    u8 state;          /* 0x455 */
    u8 pad456[2];
    s32 certtype;      /* 0x458 */
    s32 certidx;       /* 0x45c */
    u8 pad460[0x480 - 0x460];
    u8 key[0x594 - 0x480]; /* 0x480 */
    u32 modlen;        /* 0x594 */
    u8 pad598[8];
    u32 explen;        /* 0x5a0 */
    u8 pad5a4[8];
    u8 subj;           /* 0x5ac */
    u8 haskey;         /* 0x5ad */
    u8 attr;           /* 0x5ae */
    u8 valid;          /* 0x5af */
    char issuer[0x100];  /* 0x5b0 */
    char subject[0x100]; /* 0x6b0 */
    char cn[0x50];       /* 0x7b0 */
    u32 host;            /* 0x800 */
    u8 *certp;           /* 0x804 */
    u32 certlen;         /* 0x808 */
    u32 now;             /* 0x80c */
    u32 (*cb)(u32 r, struct UnkStruct_020bd1b0 *s, s32 i); /* 0x810 */
} UnkStruct_020bd1b0;

void func_020d8a80(UnkStruct_RTCDate *d);
s32 func_020bcc2c(UnkStruct_020bd1b0 *c, u8 **pp, s32 depth, s32 idx, s32 mode);
u32 func_020bd090(UnkStruct_020bd1b0 *s);
BOOL func_020bd168(u32 host, const char *cn);
u32 func_020bcf6c(UnkStruct_020bd1b0 *s, void *k);

void func_020bd1b0(UnkStruct_020bd1b0 *s, u8 *p) {
    UnkStruct_RTCDate date;
    u8 *q;
    u8 k;
    u32 total;
    u32 len;
    u32 r;
    s32 i;
    s32 mode;

    total = (((p[0] << 8) + p[1]) << 8) + p[2];
    p += 3;
    s->certidx = -1;
    func_020d8a80(&date);
    s->now = ((date.year + 2000) << 16) + (date.month << 8) + date.day;
    mode = 0;
    s->subject[0] = 0;
    s->explen = 0;
    s->modlen = 0;
    i = 0;
    for (;;) {
        len = (((p[0] << 8) + p[1]) << 8) + p[2];
        p += 3;
        total -= len + 3;
        s->certtype = -1;
        s->haskey = 0;
        s->subj = 0;
        s->valid = 0;
        s->subject[0] = 0;
        s->issuer[0] = 0;
        s->cn[0] = 0;
        s->certp = p;
        s->certlen = len;
        if (func_020bcc2c(s, &p, 0, 0, mode) != 0 || s->modlen < 0x33 || s->explen == 0) {
            s->state = 9;
            return;
        }
        r = func_020bd090(s);
        if (i == 0 && s->host != 0 && func_020bd168(s->host, s->cn)) r |= 0x4000;
        k = r;
        if (k == 1 && total != 0) {
            q = p + 3;
            s->haskey = 0;
            if (func_020bcc2c(s, &q, 0, 0, 2) != 0) {
                s->state = 9;
                return;
            }
            r = (r & ~0xff) | func_020bcf6c(s, s->key);
        }
        if (s->cb != 0) r = s->cb(r, s, i);
        i++;
        if (k == 0 || r != 0 || total == 0) break;
        mode = 1;
    }
    if (r == 0) {
        s->state = 3;
    } else {
        s->state = 9;
    }
}

#pragma thumb reset

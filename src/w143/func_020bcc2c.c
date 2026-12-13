#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x458];
    u32 sigalg;        /* 0x458 */
    u32 keyalg;        /* 0x45c */
    u8 *tbs;           /* 0x460 */
    u8 *tbsend;        /* 0x464 */
    u8 pad468[0x484 - 0x468];
    u32 modlen2;       /* 0x484 */
    u8 *mod2;          /* 0x488 */
    u32 explen2;       /* 0x48c */
    u8 *exp2;          /* 0x490 */
    u8 mod[0x100];     /* 0x494 */
    u32 modlen;        /* 0x594 */
    u8 exp[8];         /* 0x598 */
    u32 explen;        /* 0x5a0 */
    u8 *sig;           /* 0x5a4 */
    u32 siglen;        /* 0x5a8 */
    u8 subj;           /* 0x5ac */
    u8 key;            /* 0x5ad */
    u8 attr;           /* 0x5ae */
    u8 valid;          /* 0x5af */
    char issuer[0x100];  /* 0x5b0 */
    char subject[0x100]; /* 0x6b0 */
    char cn[0x50];       /* 0x7b0 */
    u8 pad800[0xc];
    u32 now;             /* 0x80c */
} UnkStruct_020bcc2c;

extern const char *data_0211377c[6];

s32 func_020bcb30(u8 **pp);
void func_020d5208(const void *src, void *dst, u32 n);
u32 func_020e378c(const char *s);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020bcb74(char *dst, const char *src, s32 n);
u32 func_020bcbc0(u8 *s, s32 type);

s32 func_020bcc2c(UnkStruct_020bcc2c *c, u8 **pp, s32 depth, s32 idx, s32 mode) {
    u8 *p;
    u32 tag;
    s32 len;
    s32 i;
    u8 *end;
    u32 t;
    u8 *q;
    const char *s;

    p = *pp;
    tag = *p++;
    len = func_020bcb30(&p);
    if (len < 0 || len > 0x7d0) return 1;
    switch (tag & 0x1f) {
    case 2:
        if (c->key) {
            if (idx == 0) {
                while (*p == 0) {
                    p++;
                    len--;
                }
                switch (mode) {
                case 0:
                    if (len <= 0x100) {
                        func_020d5208(p, c->mod, len);
                        c->modlen = len;
                    }
                    break;
                case 2:
                    c->modlen2 = len;
                    c->mod2 = p;
                    break;
                }
            } else if (idx == 1) {
                while (*p == 0) {
                    p++;
                    len--;
                }
                switch (mode) {
                case 0:
                    if (len <= 8) {
                        func_020d5208(p, c->exp, len);
                        c->explen = len;
                    }
                    break;
                case 2:
                    c->explen2 = len;
                    c->exp2 = p;
                    break;
                }
            }
        }
        p += len;
        break;
    case 3:
        if (depth == 1 && mode != 2) {
            c->sig = p + 1;
            c->siglen = len - 1;
        }
        if (c->key) {
            p++;
            if (func_020bcc2c(c, &p, depth, 0, mode)) return 1;
            c->key = 0;
        } else {
            p += len;
        }
        break;
    case 6:
        q = p;
        for (i = 0; i < 6; i++) {
            s = data_0211377c[i];
            if (func_020e1324(q, s, func_020e378c(s)) == 0) {
                switch (i) {
                case 1:
                case 2:
                    if (mode == 0) c->keyalg = i;
                    c->key = i;
                    break;
                case 3:
                case 4:
                    if (mode != 2) c->sigalg = i;
                    break;
                case 5:
                    if (mode != 2) c->attr = i;
                    break;
                }
                break;
            }
        }
        p += len;
        break;
    case 12:
    case 19:
    case 20:
    case 22:
        if (mode != 2) {
            if (c->subj) {
                func_020bcb74(c->subject, (const char *)p, len);
                if (c->attr == 5 && len <= 0x4f) {
                    func_020d5208(p, c->cn, len);
                    c->cn[len] = 0;
                }
            } else {
                func_020bcb74(c->issuer, (const char *)p, len);
            }
        }
        c->attr = 0;
        p += len;
        break;
    case 23:
    case 24:
        if (mode != 2) {
            t = func_020bcbc0(p, tag & 0x1f);
            if (idx == 0) {
                if (c->now >= t) c->valid = 1;
            } else {
                if (c->now > t) c->valid = 0;
            }
        }
        p += len;
        c->subj = 1;
        break;
    case 16:
        if (depth == 0 && idx == 0 && mode != 2) c->tbs = p;
        end = p + len;
        for (i = 0; p < end; ) {
            if (func_020bcc2c(c, &p, depth + 1, i++, mode)) return 1;
        }
        if (depth == 1 && idx == 0 && mode != 2) c->tbsend = p;
        break;
    case 17:
        end = p + len;
        while (p < end) {
            if (func_020bcc2c(c, &p, depth + 1, 0, mode)) return 1;
        }
        break;
    default:
        if (tag == 0xa0) {
            end = p + len;
            while (p < end) {
                if (func_020bcc2c(c, &p, depth + 1, 0, mode)) return 1;
            }
        } else {
            p += len;
        }
        break;
    }
    *pp = p;
    return 0;
}

#pragma thumb reset

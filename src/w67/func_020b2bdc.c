#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x28];
    u8 f28;
} UnkReq_020b2bdc;

extern char data_0211361c[];
extern char data_02113628[];
extern char data_02113614[];
extern char data_0211365c[];

s32 func_020b3860(char *buf, s32 len);
u32 func_020e378c(const char *s);
s32 func_020e6b0c(const char *a, const char *b, u32 n);
BOOL func_020b1eb8(char *s);
void func_020b2864(UnkReq_020b2bdc *r, char *key, char *val);
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

void func_020b2bdc(UnkReq_020b2bdc *r, char *buf, s32 len) {
    char name[0x80];
    s32 kind;
    char *key;
    BOOL neg = FALSE;
    s32 n;
    char *tok;
    char *val;
    u32 b;
    s32 idx;

    if (*buf == 0) {
        return;
    }
    n = func_020b3860(buf, len);
    if (n < 0) {
        return;
    }
    tok = buf;
    buf += n;
    len -= n;
    if (func_020e6b0c(data_0211361c, tok, func_020e378c(data_0211361c)) != 0) {
        return;
    }
    if (len < 1) {
        return;
    }
    b = *(u8 *)buf;
    buf++;
    len--;
    if ((b & 0x80) == 0x80) {
        neg = TRUE;
        b ^= 0x80;
    }
    if (b > 7) {
        return;
    }
    if (neg == TRUE) {
        r->f28 |= (u8)(s8)(0xff << b);
    } else {
        r->f28 |= (u8)(1 << b);
    }
    if (len < 1) {
        return;
    }
    while (len > 0) {
        kind = *buf;
        buf++;
        len--;
        if (kind < 0 || kind > 2) {
            func_0209c578(4, 0, 2, data_02113628, kind);
            return;
        }
        while (*buf != 0) {
            n = func_020b3860(buf, len);
            if (n < 0) {
                return;
            }
            key = buf;
            buf += n;
            len -= n;
            if (kind == 0) {
                n = func_020b3860(buf, len);
                if (n < 0) {
                    return;
                }
                val = buf;
                buf += n;
                len -= n;
                if (!func_020b1eb8(key)) {
                    func_020b2864(r, key, val);
                }
            } else {
                if (len < 1) {
                    return;
                }
                idx = *buf;
                buf++;
                len--;
                while (*buf != 0) {
                    n = func_020b3860(buf, len);
                    if (n < 0) {
                        return;
                    }
                    val = buf;
                    buf += n;
                    len -= n;
                    func_020d680c(name, data_02113614, key, idx);
                    func_020b2864(r, name, val);
                    idx++;
                }
                if (len > 0) {
                    buf++;
                    len--;
                }
            }
        }
        if (len > 0) {
            if (*buf != 0) {
                func_0209c578(4, 0, 2, data_0211365c);
                return;
            }
            buf++;
            len--;
        }
    }
}

#pragma thumb reset

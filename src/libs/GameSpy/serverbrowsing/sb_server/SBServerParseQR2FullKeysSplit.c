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

s32 NTSLengthSB(char *buf, s32 len);
u32 strlen(const char *s);
s32 strnicmp(const char *a, const char *b, u32 n);
BOOL qr2_internal_is_master_only_key(char *s);
void SBServerAddKeyValue(UnkReq_020b2bdc *r, char *key, char *val);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void SBServerParseQR2FullKeysSplit(UnkReq_020b2bdc *r, char *buf, s32 len) {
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
    n = NTSLengthSB(buf, len);
    if (n < 0) {
        return;
    }
    tok = buf;
    buf += n;
    len -= n;
    if (strnicmp(data_0211361c, tok, strlen(data_0211361c)) != 0) {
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
            gsDebugFormat(4, 0, 2, data_02113628, kind);
            return;
        }
        while (*buf != 0) {
            n = NTSLengthSB(buf, len);
            if (n < 0) {
                return;
            }
            key = buf;
            buf += n;
            len -= n;
            if (kind == 0) {
                n = NTSLengthSB(buf, len);
                if (n < 0) {
                    return;
                }
                val = buf;
                buf += n;
                len -= n;
                if (!qr2_internal_is_master_only_key(key)) {
                    SBServerAddKeyValue(r, key, val);
                }
            } else {
                if (len < 1) {
                    return;
                }
                idx = *buf;
                buf++;
                len--;
                while (*buf != 0) {
                    n = NTSLengthSB(buf, len);
                    if (n < 0) {
                        return;
                    }
                    val = buf;
                    buf += n;
                    len -= n;
                    OS_SPrintf(name, data_02113614, key, idx);
                    SBServerAddKeyValue(r, name, val);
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
                gsDebugFormat(4, 0, 2, data_0211365c);
                return;
            }
            buf++;
            len--;
        }
    }
}

#pragma thumb reset

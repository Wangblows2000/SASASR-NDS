#include <nitro/types.h>

#pragma thumb on
#pragma opt_common_subs off

typedef struct {
    const char *name;
    s32 type;
} UnkKey_020b43d4;

typedef struct UnkStruct_020b43d4 {
    s32 state;
    u8 pad4[4];
    void *keys;
    u8 padc[0x7c - 0xc];
    u8 *buf;
    s32 buflen;
    const char *strs[0xff];
    s32 nstrs;
    s32 count;
    void (*cb)(struct UnkStruct_020b43d4 *c, s32 ev, void *a, void *ud);
    u8 pad48c[8];
    void *ud;
    u8 pad498[0x6a4 - 0x498];
    u32 ip;
    u8 pad6a8[4];
    u16 port;
    u8 pad6ae[0x6c0 - 0x6ae];
    u8 crypt[0x7c8 - 0x6c0];
    u32 flags;
    s32 sub;
    u16 f7d0;
} UnkStruct_020b43d4;

extern void *SBNullServer;

void InitCryptKey(UnkStruct_020b43d4 *c, u8 *key, s32 n);
void GOADecrypt(void *s, u8 *buf, s32 len);
s32 NTSLengthSB(u8 *p, s32 len);
void SBSetLastListErrorPtr(UnkStruct_020b43d4 *c, u8 *p);
const char *SBRefStr(void *c, u8 *s);
void *ArrayNew(s32 size, s32 n, void *f);
s32 ArrayLength(void *arr);
void ArrayAppend(void *arr, void *e);
s32 IncomingServerParse(UnkStruct_020b43d4 *c, u8 *p, s32 len);
void memmove(void *d, const void *s, u32 n);

s32 ProcessMainListData(UnkStruct_020b43d4 *c) {
    s32 len;
    u8 *p;
    s32 n;
    s32 m;
    s32 k;
    UnkKey_020b43d4 key;

    len = c->buflen;
    p = c->buf;
    switch (c->sub) {
    case 0:
        if (len < 1) {
            goto end;
        }
        n = (p[0] ^ 0xec) + 2;
        if (len < n) {
            goto end;
        }
        k = p[(u32)(n - 1)] ^ 0xea;
        m = n + k;
        if (len < m) {
            goto end;
        }
        InitCryptKey(c, p + n, k);
        c->sub = 1;
        __memcpy(&c->f7d0, p + 1, 2);
        len -= m;
        p += m;
        c->f7d0 = ((c->f7d0 >> 8) & 0xff) | ((c->f7d0 << 8) & 0xff00);
        GOADecrypt(c->crypt, p, len);
    case 1:
        if (len < 6) {
            goto end;
        }
        __memcpy(&c->ip, p, 4);
        c->cb(c, 6, SBNullServer, c->ud);
        __memcpy(&c->port, p + 4, 2);
        if (c->port == 0xffff) {
            if (NTSLengthSB(p + 6, len - 6) == -1) {
                goto end;
            }
            SBSetLastListErrorPtr(c, p + 6);
            c->cb(c, 5, SBNullServer, c->ud);
            if (c->buf == NULL) {
                goto end;
            }
        }
        p += 6;
        len -= 6;
        if ((c->flags & 2) || c->port == 0xffff) {
            c->sub = 5;
            c->state = 2;
            goto end;
        }
        c->sub = 2;
        c->count = -1;
    case 2:
        if (c->count == -1) {
            if (len < 1) {
                goto end;
            }
            n = p[0];
            c->count = n;
            c->keys = ArrayNew(8, n, NULL);
            if (c->keys == NULL) {
                return 5;
            }
            p++;
            len--;
        }
        if (c->count > ArrayLength(c->keys)) {
            do {
                if (len < 2) {
                    break;
                }
                n = NTSLengthSB(p + 1, len - 1);
                if (n == -1) {
                    break;
                }
                key.type = p[0];
                key.name = SBRefStr(c, p + 1);
                ArrayAppend(c->keys, &key);
                p += n + 1;
                len -= n + 1;
            } while (c->count > ArrayLength(c->keys));
        }
        if (c->count > ArrayLength(c->keys)) {
            goto end;
        }
        c->sub = 3;
        c->count = -1;
    case 3:
        if (c->count == -1) {
            if (len < 1) {
                goto end;
            }
            c->count = p[0];
            p++;
            len--;
            c->nstrs = 0;
        }
        if (c->count > c->nstrs) {
            do {
                n = NTSLengthSB(p, len);
                if (n == -1) {
                    break;
                }
                c->strs[c->nstrs++] = SBRefStr(c, p);
                p += n;
                len -= n;
            } while (c->count > c->nstrs);
        }
        if (c->count > c->nstrs) {
            goto end;
        }
        c->sub = 4;
    case 4:
        if (len < 5) {
            goto end;
        }
        do {
            n = IncomingServerParse(c, p, len);
            if (n == -2) {
                return 5;
            }
            if (n == -1) {
                c->sub = 5;
                c->state = 2;
                len -= 5;
                p += 5;
                c->cb(c, 3, SBNullServer, c->ud);
                goto end;
            }
            p += n;
            len -= n;
            if (c->buf == NULL) {
                n = 0;
            }
        } while (n != 0);
        break;
    }
end:
    if (c->buf == NULL) {
        return 0;
    }
    if (len != 0) {
        memmove(c->buf, p, len);
    }
    c->buflen = len;
    return 0;
}

#pragma thumb reset

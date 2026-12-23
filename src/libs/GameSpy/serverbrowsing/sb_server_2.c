#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/qr2/qr2regkeys.h"
#include "libs/GameSpy/serverbrowsing/sb_queryengine.h"
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/extras/extras.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkHdr_020b2aac UnkHdr_020b2aac;

struct UnkHdr_020b2aac {
    u16 count;
    char name[0x82];
};

#pragma thumb on

void SBServerParseKeyVals(void *c, char *s) {
    char *k;
    char *v;
    for (k = mytok(s + 1, '\\'); k != 0; k = mytok(0, '\\')) {
        v = mytok(0, '\\');
        if (v == 0) {
            v = data_02113610;
        }
        if (CheckValidKey(k) && !qr2_internal_is_master_only_key(k)) {
            SBServerAddKeyValue(c, (u32)k, (u32)v);
        }
    }
}

void SBServerParseQR2FullKeysSingle(void *r, char *buf, s32 len) {
    UnkHdr_020b2aac hdr;
    s32 cnt;
    char *names;
    s32 ncols;
    s32 k;
    s32 row;
    s32 c;
    s32 n;
    char *key;
    char *val;

    while (*buf != 0) {
        n = NTSLengthSB(buf, len);
        if (n < 0) {
            return;
        }
        key = buf;
        len -= n;
        buf += n;
        n = NTSLengthSB(buf, len);
        if (n < 0) {
            return;
        }
        val = buf;
        buf += n;
        len -= n;
        if (!qr2_internal_is_master_only_key(key)) {
            SBServerAddKeyValue(r, (u32)key, (u32)val);
        }
    }
    buf++;
    len--;
    for (k = 0; k < 2; k++) {
        if (len < 2) {
            return;
        }
        {
            u8 *d = (u8 *)&hdr.count;
            d[0] = ((u8 *)buf)[0];
            d[1] = ((u8 *)buf)[1];
        }
        len -= 2;
        buf += 2;
        names = buf;
        hdr.count = (u16)(((hdr.count >> 8) & 0xff) | ((hdr.count << 8) & 0xff00));
        ncols = 0;
        while (*buf != 0) {
            n = NTSLengthSB(buf, len);
            if (n < 0 || n > 100) {
                return;
            }
            buf += n;
            ncols++;
            len -= n;
        }
        row = 0;
        cnt = hdr.count;
        buf++;
        len--;
        for (; row < cnt; row++) {
            char *col = names;
            for (c = 0; c < ncols; c++) {
                if ((n = NTSLengthSB(buf, len)) < 0) {
                    return;
                }
                OS_SPrintf(hdr.name, data_02113614, col, row);
                SBServerAddKeyValue(r, (u32)hdr.name, (u32)buf);
                buf += n;
                len -= n;
                col += strlen(col) + 1;
            }
        }
    }
}

void SBServerParseQR2FullKeysSplit(_SBServer *r, char *buf, s32 len) {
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
    if (((s32 (*)(const char *, const char *, u32))strnicmp)(data_0211361c, tok, strlen(data_0211361c)) != 0) {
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
        r->splitResponseBitmap |= (u8)(s8)(0xff << b);
    } else {
        r->splitResponseBitmap |= (u8)(1 << b);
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
                    SBServerAddKeyValue((UnkStruct_020b2864 *)r, (u32)key, (u32)val);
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
                    SBServerAddKeyValue((UnkStruct_020b2864 *)r, (u32)name, (u32)val);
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

u32 StringHash_sb_server(const s8 *s, u32 n) {
    u32 h = 0;
    s32 c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = __lower_mapC[c];
        }
        h *= 0x9ccf9319; h += c;
        s++;
    }
    return h % n;
}

void KeyValFree(u8 *p0) {
    SBReleaseStr(0, *(u32 *)p0);
    SBReleaseStr(0, *(u32 *)((u8 *)p0 + 0x4));
}

void KeyValHashKey(u8 *p0) {
    ((s32 (*)())StringHash_sb_server)(*(u32 *)p0);
}

s32 KeyValCompareKey(const char **a, const char **b) {
    if (*a == 0 || *b == 0) {
        return 1;
    }
    return ((s32 (*)(const char *, const char *))stricmp)(*a, *b);
}

s32 SBServerGetPing(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x1c);
}

_SBServer *SBAllocServer(void *unused, u32 a, u16 b) {
    _SBServer *p = ((void * (*)(u32))gsimalloc)(sizeof(_SBServer));
    if (p == 0) {
        return 0;
    }
    p->keyvals = ((void * (*)(s32, s32, s32, void *, void *, void *))TableNew2)(8, 8, 4, KeyValHashKey, KeyValCompareKey, KeyValFree);
    if (p->keyvals == 0) {
        gsifree((s32)p);
        return 0;
    }
    p->state = 0;
    p->flags = 0;
    p->next = 0;
    p->updatetime = 0;
    p->icmpip = 0;
    p->publicip = a;
    p->publicport = b;
    p->privateip = 0;
    p->privateport = 0;
    return p;
}

void SBServerSetFlags(u8 *p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x15) = p1;
}

void SBServerSetPrivateAddr(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
    *(u16 *)((u8 *)p0 + 0xc) = p2;
}

void SBServerSetICMPIP(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x10) = p1;
}

void SBServerSetState(u8 *p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x14) = p1;
}

s32 SBServerGetState(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0x14);
}

s32 SBIsNullServer(s32 p0) {
    if ((s32)p0 == *(u32 *)((u8 *)sTokenPos_sb_server + 0x8)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset


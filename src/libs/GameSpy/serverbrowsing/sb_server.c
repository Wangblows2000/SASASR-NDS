#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtold.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/MSL/extras/extras.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkPair_020b2864 UnkPair_020b2864;
typedef struct UnkPair_020b28c4 UnkPair_020b28c4;

struct UnkPair_020b2864 {
    u32 a;
    u32 b;
};

struct UnkPair_020b28c4 {
    const char *key;
    char *val;
};

#pragma thumb on

void RefStringHash(u8 *p0) {
    ((s32 (*)())StringHash_sb_server)(*(u32 *)p0);
}

void RefStringCompare(u8 *p0, u8 *p1) {
    ((s32 (*)())stricmp)(*(u32 *)p0, *(u32 *)p1);
}

void RefStringFree(u8 *p0) {
    gsifree(*(u32 *)p0);
}

void SBRefStrHash(void) {
    if (*(u32 *)((u8 *)sTokenPos_sb_server + 0x4) == 0) {
        s32 t0 = (s32)TableNew2(8, 0x64, 2, (W33Hash)(u32)RefStringHash, (W33Cmp)(u32)RefStringCompare, (W33ElemFree)(u32)RefStringFree);
        *(u32 *)((u8 *)sTokenPos_sb_server + 0x4) = t0;
    }
}

void SBRefStrHashCleanup(void) {
    s32 t0 = *(u32 *)((u8 *)sTokenPos_sb_server + 0x4);
    if (t0 != 0) {
        s32 t1 = TableCount((HashImplementation *)t0);
        if (t1 == 0) {
            TableFree((HashImplementation *)*(u32 *)((u8 *)sTokenPos_sb_server + 0x4));
            *(u32 *)((u8 *)sTokenPos_sb_server + 0x4) = 0;
        }
    }
}

void SBServerFree(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    TableFree((HashImplementation *)*(u32 *)((u8 *)*(u32 *)p0 + 0x18));
    *(u32 *)((u8 *)t0 + 0x18) = 0;
    gsifree(t0);
}

void SBServerAddKeyValue(UnkStruct_020b2864 *c, u32 a, u32 b) {
    UnkPair_020b2864 pr;
    pr.a = (u32)SBRefStr(0, (char *)a);
    pr.b = (u32)SBRefStr(0, (char *)b);
    TableEnter((HashImplementation *)c->f18, &pr);
    gsDebugFormat(4, 4, 0x10, data_021135e0, a, b);
}

void SBServerAddIntKeyValue(void *c, const char *key, s32 v) {
    char tmp[0x14];
    OS_SPrintf(tmp, data_02113604, v);
    SBServerAddKeyValue(c, (u32)key, (u32)tmp);
}

char *SBServerGetStringValue(UnkStruct_020b28c4 *c, const char *key, char *def) {
    UnkPair_020b28c4 k;
    UnkPair_020b28c4 *e;
    char *s;
    if (c == 0) {
        return 0;
    }
    k.key = key;
    e = (UnkPair_020b28c4 *)TableLookup((u8 *)c->f18, (s32)&k);
    if (e == 0 || strlen(s = e->val) == 0) {
        return def;
    }
    return s;
}

s32 SBServerGetIntValue(void *c, const char *key, s32 def) {
    char *s;
    const char *p;
    s32 d;
    if (c == 0) {
        return def;
    }
    if (strcmp(key, data_02113608) == 0) {
        return SBServerGetPing(c);
    }
    s = SBServerGetStringValue(c, key, 0);
    if (s == 0) {
        return def;
    }
    p = (s[0] != '-') ? s : s + 1;
    d = ((u8)*p >= 0x80) ? 0 : (__ctype_mapC[(u8)*p] & 8);
    if (d == 0) {
        return def;
    }
    return ((s32 (*)(const char *))atoi)(s);
}

double SBServerGetFloatValue(void *c, const char *key, double def) {
    char *s = SBServerGetStringValue(c, key, NULL);
    if (s != NULL) {
        def = ((double (*)(const char *))atof)(s);
    }
    return def;
}

s32 SBServerGetPublicInetAddress(u8 *p0) {
    return *(u32 *)p0;
}

u16 SBServerGetPublicQueryPort(UnkStruct_020b2990 *p) {
    return (u16)(((p->v >> 8) & 0xff) | ((p->v << 8) & 0xff00));
}

s32 SBServerGetPublicQueryPortNBO(u8 *p0) {
    return *(u16 *)((u8 *)p0 + 0x4);
}

s32 SBServerHasPrivateAddress(u8 *p0) {
    if ((2 & *(u8 *)((u8 *)p0 + 0x15)) == 2) {
        return 1;
    }
    return 0;
}

s32 SBServerGetPrivateInetAddress(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x8);
}

u16 SBServerGetPrivateQueryPort(UnkStruct_020b29c4 *p) {
    return (u16)(((p->v >> 8) & 0xff) | ((p->v << 8) & 0xff00));
}

void SBServerSetNext(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x24) = p1;
}

s32 SBServerGetNext(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x24);
}

BOOL CheckValidKey(const char *s) {
    UnkStrs_020b29e4 t = sInvalidKeys_sb_server;
    u32 i;
    for (i = 0; i < 2; i++) {
        if (strcmp(s, t.s[i]) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset


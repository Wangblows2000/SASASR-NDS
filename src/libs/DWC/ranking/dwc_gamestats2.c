#include <nitro/types.h>
#include "libs/DWC/ranking/dwc_gamestats2.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/ghttp/dwc_ghttp.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/math/sha1.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkArg_0208ea6c UnkArg_0208ea6c;
typedef struct UnkKey_0210ea14 UnkKey_0210ea14;
typedef struct UnkStruct_0210e9e4_DWCi_Gamestats2GetRandByte UnkStruct_0210e9e4_DWCi_Gamestats2GetRandByte;
typedef struct UnkStruct_0210e9e4_DWCi_Gamestats2Process UnkStruct_0210e9e4_DWCi_Gamestats2Process;
typedef struct UnkStruct_0210e9e4_DWCi_Gamestats2SetKey UnkStruct_0210e9e4_DWCi_Gamestats2SetKey;

struct UnkStruct_0210e9e4_DWCi_Gamestats2GetRandByte {
    u8 pad[0x44];
    u32 mul;
    u32 add;
    u32 mod;
};

struct UnkStruct_0210e9e4_DWCi_Gamestats2Process {
    s32 state;
    u32 unk4;
    s32 unk8;
    u8 pad[0x48];
    u32 unk54;
};

struct UnkStruct_0210e9e4_DWCi_Gamestats2SetKey {
    u8 pad[0xc];
    u32 unkC;
    u8 pad10[0x34];
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
};

struct UnkKey_0210ea14 { u8 b[0x14]; };

struct UnkArg_0208ea6c {
    char *path;
    s32 len;
};

#pragma thumb on

u32 DWCi_Gamestats2GetEncodedLength(u32 x) {
    return (x / 3 + (x % 3 != 0 ? 1 : 0)) * 4;
}

void DWCi_Gamestats2SeedRand(s32 p0) {
    *(u32 *)sRandValue_dwc_gamestats2 = (((s32)p0 << 0x10) | (s32)p0);
}

u8 DWCi_Gamestats2GetRandByte(void) {
    (*(s32 *)sRandValue_dwc_gamestats2) = ((*(UnkStruct_0210e9e4_DWCi_Gamestats2GetRandByte *)&sWork_dwc_gamestats2).add + (*(UnkStruct_0210e9e4_DWCi_Gamestats2GetRandByte *)&sWork_dwc_gamestats2).mul * (*(s32 *)sRandValue_dwc_gamestats2)) % (*(UnkStruct_0210e9e4_DWCi_Gamestats2GetRandByte *)&sWork_dwc_gamestats2).mod;
    return (*(s32 *)sRandValue_dwc_gamestats2) >> 16;
}

BOOL DWCi_Gamestats2SetKey(const char *name, const char *key, u32 a2, u32 a3, u32 mask, u32 a5) {
    s32 cnt = 0;
    s32 i;
    (*(UnkStruct_0210e9e4_DWCi_Gamestats2SetKey *)&sWork_dwc_gamestats2).unkC = 0;
    if (strlen(name) >= 0x20) {
        return cnt;
    }
    if (strlen(key) != 0x14) {
        return cnt;
    }
    if ((a2 - 5) & 7) {
        return cnt;
    }
    if (!(a3 & 1)) {
        return cnt;
    }
    for (i = 0; i < 32; i++) {
        if (((mask >> i) & 1) == 1) {
            cnt++;
        }
    }
    if (cnt != 1) {
        return FALSE;
    }
    strncpy(data_0210e9f4, name, 0x20);
    *(UnkKey_0210ea14 *)((char *)&data_0210ea14) = *(const UnkKey_0210ea14 *)key;
    (*(UnkStruct_0210e9e4_DWCi_Gamestats2SetKey *)&sWork_dwc_gamestats2).unk44 = a2;
    (*(UnkStruct_0210e9e4_DWCi_Gamestats2SetKey *)&sWork_dwc_gamestats2).unk48 = a3;
    (*(UnkStruct_0210e9e4_DWCi_Gamestats2SetKey *)&sWork_dwc_gamestats2).unk4C = mask;
    (*(UnkStruct_0210e9e4_DWCi_Gamestats2SetKey *)&sWork_dwc_gamestats2).unk50 = a5;
    (*(UnkStruct_0210e9e4_DWCi_Gamestats2SetKey *)&sWork_dwc_gamestats2).unkC = 1;
    return TRUE;
}

#pragma thumb reset

/* context at sWork_dwc_gamestats2 (layout compatible with src/w31/DWCi_Gamestats2Process.c) */

#pragma thumb on

BOOL DWCi_Gamestats2CheckResponse(u8 *buf, s32 len) {
    char hexout[41];
    u8 digest[20];
    UnkHex_0208e52c hex = data_020fdef4;
    s32 n;
    u8 *p;
    u8 *q;
    s32 o;
    s32 i;

    if (len <= 40) {
        return FALSE;
    }
    n = len - 40;
    p = ((void * (*)(u32, u32))DWC_Alloc)(8, DWCi_Gamestats2GetEncodedLength(n) + 0x29);
    if (p == 0) {
        return FALSE;
    }
    *(UnkStr20_0208e52c *)p = data_0210ea14;
    B64Encode(buf, p + 0x14, n, 2);
    o = DWCi_Gamestats2GetEncodedLength(n);
    q = p + 0x14;
    q += o;
    *(UnkStr20_0208e52c *)q = data_0210ea14;
    MATH_CalcSHA1(digest, p, DWCi_Gamestats2GetEncodedLength(n) + 0x28);
    ((void (*)(u32, void *, u32))DWC_Free)(8, p, 0);
    for (i = 0; i < 20; i++) {
        hexout[i * 2] = hex.s[digest[i] >> 4];
        hexout[i * 2 + 1] = hex.s[digest[i] & 0xf];
    }
    hexout[40] = 0;
    len -= 40;
    if (strncmp(buf + len, hexout, 40) != 0) {
        return FALSE;
    }
    sWork_dwc_gamestats2.payload = buf;
    sWork_dwc_gamestats2.payloadLength = n;
    return TRUE;
}

void DWCi_Gamestats2ProgressCallback(void) {
}

#pragma thumb reset

/* context at sWork_dwc_gamestats2 (layout compatible with src/w31/DWCi_Gamestats2Process.c) */

#pragma thumb on

void DWCi_Gamestats2CompletedCallback(u8 *buf, s32 len, s32 err) {
    sWork_dwc_gamestats2.requestId = -1;
    if (sWork_dwc_gamestats2.state == 1) {
        return;
    }
    if (err == 0) {
    switch (sWork_dwc_gamestats2.state) {
    case 5:
        if (len == 0x20) {
            DWCGamestats2HashInput msg;
            u8 *d = (u8 *)sWork_dwc_gamestats2.urlHash + 0x14;
            UnkHex_0208e52c hex = data_020fdf08;
            s32 i;
            {
                u8 *dst = (u8 *)&(*(UnkStr20_0208e52c *)&msg.key);
                const u8 *src = (const u8 *)&data_0210ea14;
                u32 k = 20; do { *dst++ = *src++; } while (--k);
            }
            memcpy(msg.challenge, buf, 0x20);
            MATH_CalcSHA1(d, &msg, 0x34);
            for (i = 0; i < 20; i++) {
                sWork_dwc_gamestats2.urlHash[i * 2] = hex.s[d[i] >> 4];
                sWork_dwc_gamestats2.urlHash[i * 2 + 1] = hex.s[d[i] & 0xf];
            }
            *(sWork_dwc_gamestats2.urlHash - strlen(data_0210ea84)) = '&';
            strncpy(sHash_dwc_gamestats2, sWork_dwc_gamestats2.urlHash, 0x29);
            sWork_dwc_gamestats2.state = 6;
        } else {
            DWCi_Gamestats2SetError();
        }
        DWCi_GsFree((s32)buf);
        return;
    case 7:
        if (strncmp(buf, data_0210ea8c, strlen(data_0210ea8c)) == 0) {
            DWCi_GsFree((s32)buf);
            DWCi_Gamestats2SetError();
            return;
        }
        if (sWork_dwc_gamestats2.response) {
            DWCi_GsFree((s32)sWork_dwc_gamestats2.response);
            sWork_dwc_gamestats2.response = 0;
        }
        if (!DWCi_Gamestats2CheckResponse(buf, len)) {
            DWCi_GsFree((s32)buf);
            DWCi_Gamestats2SetError();
            return;
        }
        if (sWork_dwc_gamestats2.validateCallback && !sWork_dwc_gamestats2.validateCallback(buf, len)) {
            DWCi_GsFree((s32)buf);
            DWCi_Gamestats2SetError();
            return;
        }
        sWork_dwc_gamestats2.response = buf;
        sWork_dwc_gamestats2.responseLength = len;
        sWork_dwc_gamestats2.state = 8;
        return;
    }
    } else {
        DWCi_Gamestats2SetError();
    }
}

#pragma thumb reset

/* context at sWork_dwc_gamestats2 (layout compatible with src/w31/DWCi_Gamestats2Process.c) */

#pragma thumb on

s32 DWCi_Gamestats2EncodeData(char *out, u8 *a, s32 alen, u8 *b, u32 blen) {
    u32 sum = 0;
    s32 total = blen + alen;
    u8 *p;
    s32 i;
    u32 v;

    p = ((void * (*)(u32, u32))DWC_Alloc)(8, total + 4);
    if (p == 0) {
        return 2;
    }
    for (i = 0; i < alen; i++) {
        p[i + 4] = a[i];
    }
    for (i = 0; i < (s32)blen; i++) {
        (p + alen)[i + 4] = b[i];
    }
    for (i = 0; i < total; i++) {
        sum += p[i + 4];
    }
    DWCi_Gamestats2SeedRand(sum);
    for (i = 0; i < total; i++) {
        p[i + 4] ^= DWCi_Gamestats2GetRandByte();
    }
    v = sum ^ sWork_dwc_gamestats2.checksumMask;
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
    B64Encode(p, out, total + 4, 2);
    ((void (*)(u32, void *, u32))DWC_Free)(8, p, 0);
    out[DWCi_Gamestats2GetEncodedLength(total + 4)] = 0;
    return 0;
}

#pragma thumb reset

/* context at sWork_dwc_gamestats2 (layout compatible with src/w31/DWCi_Gamestats2Process.c) */

#pragma thumb on

void DWCi_Gamestats2Initialize(s32 mode, u8 *cfg) {
    char name[21];
    char tmp[9] = {0};
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    sWork_dwc_gamestats2.requestId = -1;
    sWork_dwc_gamestats2.url = 0;
    sWork_dwc_gamestats2.urlHash = 0;
    sWork_dwc_gamestats2.urlData = 0;
    sWork_dwc_gamestats2.response = 0;
    sWork_dwc_gamestats2.responseLength = 0;
    switch (mode) {
    case 0:
        sServerUrl_dwc_gamestats2 = data_0210ea94;
        break;
    case 1:
        sServerUrl_dwc_gamestats2 = data_0210eabc;
        break;
    case 2:
        sServerUrl_dwc_gamestats2 = data_0210eae0;
        break;
    }
    strncpy(name, (char *)cfg, 0x14);
    name[20] = 0;
    a = strtoul(strncpy(tmp, (char *)cfg + 0x14, 8), 0, 0x10);
    b = strtoul(strncpy(tmp, (char *)cfg + 0x1c, 8), 0, 0x10);
    c = strtoul(strncpy(tmp, (char *)cfg + 0x24, 8), 0, 0x10);
    d = strtoul(strncpy(tmp, (char *)cfg + 0x2c, 8), 0, 0x10);
    DWCi_Gamestats2SetKey(cfg + 0x34, name, a, b, c, d);
    ((void (*)(u32))DWC_InitGHTTP)(0);
    sWork_dwc_gamestats2.state = 3;
    sWork_dwc_gamestats2.isInitialized = 1;
}

void DWCi_Gamestats2SetError(void) {
    s32 t0 = DWCi_IsError();
    if (t0 == 0) {
        DWCi_SetError(6, 0xfffea048);
    }
    *(u32 *)((u8 *)&sWork_dwc_gamestats2) = 1;
}

s32 DWCi_Gamestats2Process(void) {
    switch ((*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).state) {
    case 0:
        break;
    case 1:
        DWCi_Gamestats2SetError();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        (*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).unk8 = DWC_GetGHTTPDataEx((*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).unk54, 0, 0, (s32)DWCi_Gamestats2ProgressCallback, (s32)DWCi_Gamestats2CompletedCallback, 0);
        if ((*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).unk8 >= 0) {
            (*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).state = 5;
        } else {
            DWCi_Gamestats2SetError();
        }
        break;
    case 5:
        if (DWC_ProcessGHTTP() == 0) {
            DWCi_Gamestats2SetError();
        }
        break;
    case 6:
        (*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).unk8 = DWC_GetGHTTPDataEx((*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).unk54, 0, 0, (s32)DWCi_Gamestats2ProgressCallback, (s32)DWCi_Gamestats2CompletedCallback, 0);
        if ((*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).unk8 >= 0) {
            (*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).state = 7;
        } else {
            DWCi_Gamestats2SetError();
        }
        break;
    case 7:
        if (DWC_ProcessGHTTP() == 0) {
            DWCi_Gamestats2SetError();
        }
        break;
    case 8:
        break;
    }
    return (*(UnkStruct_0210e9e4_DWCi_Gamestats2Process *)&sWork_dwc_gamestats2).state;
}

void DWCi_Gamestats2Cancel(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x8);
    if (t0 >= 0) {
        DWC_CancelGHTTPRequest(t0);
    }
    *(u32 *)((u8 *)&sWork_dwc_gamestats2) = 0;
}

void DWCi_Gamestats2Shutdown(void) {
    if (*(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x4) != 0) {
        s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x54);
        if (t0 != 0) {
            ((s32 (*)())DWC_Free)(8, t0, 0);
            *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x54) = 0;
        }
        s32 t1 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x60);
        s32 v2 = t1;
        if (t1 != 0) {
            DWCi_GsFree(v2);
            *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x64) = 0;
            *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x60) = 0;
            v2 = 0;
        }
        ((s32 (*)())DWC_ShutdownGHTTP)(v2);
        *(u32 *)((u8 *)&sWork_dwc_gamestats2) = 2;
        *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x4) = 0;
    }
}

s32 DWCi_Gamestats2GetResponse(u8 *p0) {
    *(u32 *)p0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x6c);
    return *(u32 *)((u8 *)((u8 *)&sWork_dwc_gamestats2) + 0x68);
}

#pragma thumb reset

/* context at sWork_dwc_gamestats2 (layout compatible with src/w31/DWCi_Gamestats2Process.c) */

#pragma thumb on

s32 DWCi_Gamestats2StartRequest(char *host, char *path, u8 *data, s32 len, BOOL (*cb)(void *, s32), BOOL flag) {
    char num[16];
    UnkArg_0208ea6c arg;
    s32 n0;
    u32 l1;
    u32 l2;
    s32 l3;
    u32 l4;
    u32 l5;
    u32 l6;
    char *p;

    if (sWork_dwc_gamestats2.isKeyValid != 1) {
        return 3;
    }
    if (sWork_dwc_gamestats2.url) {
        ((void (*)(u32, void *, u32))DWC_Free)(8, sWork_dwc_gamestats2.url, 0);
        sWork_dwc_gamestats2.url = 0;
    }
    n0 = DWCi_Gamestats2GetEncodedLength(len + 12);
    l1 = strlen(data_0210eb08);
    l2 = strlen(data_0210ea84);
    l3 = OS_SNPrintf(num, 0x10, data_0210eb10, path);
    l4 = strlen(data_0210eb14);
    l5 = strlen(host);
    l6 = strlen(sServerUrl_dwc_gamestats2);
    sWork_dwc_gamestats2.url = ((void * (*)(u32, u32))DWC_Alloc)(8, n0 + (l1 + ((l2 + (l3 + (l4 + (l5 + (l6 + strlen(data_0210e9f4)))))) + 0x29)));
    if (sWork_dwc_gamestats2.url == 0) {
        return 2;
    }
    OS_SPrintf(sWork_dwc_gamestats2.url, data_0210eb1c, sServerUrl_dwc_gamestats2, data_0210e9f4, host, path, data_0210eb38, data_0210eb64);
    p = sWork_dwc_gamestats2.url;
    sWork_dwc_gamestats2.urlData = p + strlen(p);
    sWork_dwc_gamestats2.urlHash = sWork_dwc_gamestats2.urlData - strlen(data_0210eb08) - 0x28;
    arg.path = path;
    arg.len = len;
    if (DWCi_Gamestats2EncodeData(sWork_dwc_gamestats2.urlData, (u8 *)&arg, 8, data, len) == 2) {
        ((void (*)(u32, void *, u32))DWC_Free)(8, sWork_dwc_gamestats2.url, 0);
        sWork_dwc_gamestats2.url = 0;
        return 2;
    }
    if (flag) {
        memcpy(sWork_dwc_gamestats2.urlHash, sHash_dwc_gamestats2, 0x28);
        sWork_dwc_gamestats2.state = 6;
    } else {
        *(sWork_dwc_gamestats2.urlHash - strlen(data_0210ea84)) = 0;
        sWork_dwc_gamestats2.state = 4;
    }
    sWork_dwc_gamestats2.validateCallback = cb;
    return 0;
}

s32 DWCi_Gamestats2RequestAsync(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return DWCi_Gamestats2StartRequest((char *)a, (char *)b, (u8 *)c, d, e, 0);
}

#pragma thumb reset


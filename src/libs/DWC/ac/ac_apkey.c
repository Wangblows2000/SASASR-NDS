#include <nitro/types.h>
#include "libs/DWC/ac/ac_apkey.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/math/md5.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkKeys_02070a4c UnkKeys_02070a4c;

struct UnkKeys_02070a4c {
    s8 *keyB;  /* 0x00 */
    u32 unk4;
    s8 *keyA;  /* 0x08 */
};

#pragma thumb on

BOOL DWCi_AC_IsShopSsid(const void *src) {
    u8 buf[0x18];
    DWCi_AC_DecodeShopSsid(src, buf);
    if (memcmp(buf, data_0210c09c, 8) == 0) {
        return TRUE;
    }
    return FALSE;
}

void DWCi_AC_MakeShopWepKey(const void *a, void *b) {
    u8 buf[0x18];
    DWCi_AC_DecodeShopSsid(a, buf);
    DWCi_AC_HashToWepKey(buf, b);
}

void DWCi_AC_GetShopSpotInfo(const void *src, void *dst) {
    u8 buf[0x18];
    DWCi_AC_DecodeShopSsid(src, buf);
    if (memcmp(buf, data_0210c09c, 8) == 0) {
        MI_CpuCopy8(buf + 8, dst, 10);
    }
}

s32 DWCi_AC_IsUsbSsid(s32 p0) {
    s32 t0 = memcmp((const void *)p0, data_0210c0a8, 8);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

void DWCi_AC_MakeUsbWepKey(s32 p0) {
    ((s32 (*)())DWCi_AC_CalcUsbWepKey)(((u8 *)p0 + 0xc));
}

void DWCi_AC_DecodeShopSsid(const void *src, u8 *out) {
    UnkPerm_02070a4c perm = kShopSsidPermutation_ac_apkey;
    s32 i;
    s32 j;
    u8 b;
    u8 a;
    u8 v;
    u8 *pp;
    u8 tmp;
    u8 nb;
    DWCi_AC_Base64Decode(src, out, 0x20, 0x18);
    for (i = 0; i < 0x18; i++) {
        out[i] ^= (*(UnkKeys_02070a4c *)&sKeyStrings_ac_apkey).keyA[i];
    }
    for (j = 0; j < 0x18; j++) {
        b = j;
        a = b;
        v = out[j];
        while (perm.idx[a] != 0xff) {
            pp = &perm.idx[a];
            a = *pp;
            tmp = out[a];
            nb = perm.idx[b];
            *pp = 0xff;
            out[nb] = v;
            b = a;
            v = tmp;
        }
    }
    for (i = 0; i < 0x18; i++) {
        out[i] ^= (*(UnkKeys_02070a4c *)&sKeyStrings_ac_apkey).keyB[i];
    }
}

void DWCi_AC_HashToWepKey(const void *data, void *out) {
    MATHMD5Context ctx;
    u8 digest[0x14];
    MATH_MD5Init((u8 *)&ctx);
    MATH_MD5Update(&ctx, data, 0x18);
    MATH_MD5GetHash(&ctx, digest);
    MI_CpuCopy8(digest + 3, out, 0xd);
}

void DWCi_AC_CalcUsbWepKey(u8 *src, u8 *dst) {
    u8 tmp[16];
    s32 i;

    for (i = 0; i < 13; i++) {
        dst[i] = src[i] ^ src[i % 7 + 0xd];
    }
    for (i = 0; i < 7; i++) {
        dst[i + 3] ^= src[i + 0xd];
    }
    for (i = 0; i < 13; i++) {
        dst[i] ^= sKeyStrings_ac_apkey.usbFirst[i];
    }
    MI_CpuCopy8(dst, tmp, 13);
    for (i = 0; i < 13; i++) {
        dst[kUsbKeyPermutation_ac_apkey[i]] = tmp[i];
    }
    for (i = 0; i < 13; i++) {
        dst[i] ^= sKeyStrings_ac_apkey.usbLast[i];
    }
    for (i = 0; i < 13; i++) {
        dst[i] = (kUsbKeyNibbles_ac_apkey[(dst[i] >> 4) & 0xf] << 4) | kUsbKeyNibbles_ac_apkey[dst[i] & 0xf];
    }
    for (i = 0; i < 3; i++) {
        dst[i] ^= dst[i + 6];
        dst[i + 3] ^= dst[i + 9];
        dst[i + 6] ^= *(volatile u8 *)&dst[i + 3];
        dst[i + 9] ^= dst[i];
        dst[12] = dst[i] ^ dst[12];
    }
}

static inline s32 rangeOff(u32 c, u32 lo) {
    return c - lo;
}

s32 DWCi_AC_Base64CharToValue(u32 c) {
    if (c >= 'A' && c <= 'Z') {
        return rangeOff(c, 'A');
    }
    if (c >= 'a' && c <= 'z') {
        return rangeOff(c, 'a') + 26;
    }
    if (c >= '0' && c <= '9') {
        return rangeOff(c, '0') + 52;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    return -(c != '=');
}

s32 DWCi_AC_Base64Decode(const u8 *src, u8 *dst, u32 len, u32 cap) {
    u32 buf;
    u32 w;
    s32 rem;
    s32 full;
    u32 out;
    s32 i;
    u32 v;
    s32 j;

    out = (len * 3) >> 2;
    if (cap >= out) {
        rem = len & 3;
        full = len - rem;
    } else {
        return -1;
    }
    for (i = 0; i < full; i += 4) {
        v = 0;
        for (j = 0; j < 4; j++) {
            v |= DWCi_AC_Base64CharToValue(src[i + j]) << ((3 - j) * 6);
        }
        buf = v;
        for (j = 0; j < 3; j++) {
            dst[i / 4 * 3 + j] = ((u8 *)&buf)[2 - j];
        }
    }
    if (rem != 0) {
        v = 0;
        w = 0;
        for (j = 0; j < rem; j++) {
            v |= DWCi_AC_Base64CharToValue(src[full + j]) << ((3 - j) * 6);
            w |= v;
        }
        for (j = 0; j < rem; j++) {
            dst[full * 3 / 4 + j] = ((u8 *)&w)[2 - j];
        }
    }
    return out;
}

#pragma thumb reset


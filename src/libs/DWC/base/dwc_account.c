#include <nitro/types.h>
#include "libs/DWC/base/dwc_account.h"
#include "game/Save/GameData.h"
#include "libs/DWC/base/dwc_init.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/NitroSDK/math/crc.h"
#include "libs/NitroSDK/math/md5.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_entropy.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

BOOL DWCi_Acc_SetMaskBits(u32 *p, u32 v, s32 shift, u32 mask) {
    if (~mask & v) {
        return FALSE;
    }
    *p = (*p & ~(mask << shift)) | (v << shift);
    return TRUE;
}

u64 DWCi_Acc_GetUserId(const u32 *p) {
    return ((u64)(p[0] & 0x7ff) << 32) | p[1];
}

s32 DWCi_Acc_GetPlayerId(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x8);
}

u64 DWCi_Acc_GetFriendKey(const u32 *p) {
    return ((u64)p[2] << 32) | p[1];
}

s32 DWCi_Acc_GetGsProfileId(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

void DWCi_Acc_SetUserId(u8 *p0, s32 p1, s32 p2) {
    DWCi_Acc_SetMaskBits((u32 *)p0, p2, 0, 0x7ff);
    *(u32 *)((u8 *)p0 + 0x4) = p1;
}

void DWCi_Acc_SetPlayerId(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
}

void DWCi_Acc_SetFriendKey(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0x8) = p2;
}

void DWCi_Acc_SetGsProfileId(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
}

s32 DWCi_Acc_GetFlags(u8 *p0) {
    return (0x1fffff & ((u32)*(u32 *)p0 >> 0xb));
}

s32 DWCi_Acc_GetFlag_DataType(void) {
    s32 t0 = ((s32 (*)())DWCi_Acc_GetFlags)();
    return (t0 & 3);
}

s32 DWCi_Acc_IsMutualBuddy(s32 p0) {
    s32 t0 = ((s32 (*)())DWC_IsBuddyFriendData)();
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())DWCi_Acc_IsReverseBuddy)(p0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

s32 DWC_IsBuddyFriendData(s32 p0) {
    s32 t0 = DWCi_Acc_GetFlag_DataType();
    if (t0 == 3) {
        s32 t1 = DWCi_Acc_GetFlags((u8 *)p0);
        if ((t1 & 4) == 4) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 DWCi_Acc_IsLostBuddy(void) {
    s32 t0 = ((s32 (*)())DWCi_Acc_GetFlags)();
    if ((0x10 & t0) == 0x10) {
        if ((t0 & 8) != 8) {
            return 1;
        }
    }
    return 0;
}

s32 DWCi_Acc_IsReverseBuddy(void) {
    s32 t0 = ((s32 (*)())DWCi_Acc_GetFlags)();
    if ((t0 & 8) == 8) {
        return 1;
    }
    return 0;
}

s32 DWCi_Acc_IsBuddyRequestSent(void) {
    s32 t0 = ((s32 (*)())DWCi_Acc_GetFlags)();
    if ((t0 & 0x20) == 0x20) {
        return 1;
    }
    return 0;
}

void DWC_GetFriendDataType(void) {
    DWCi_Acc_GetFlag_DataType();
}

void DWCi_Acc_SetFlags(s32 p0, s32 p1) {
    DWCi_Acc_SetMaskBits((u32 *)p0, p1, 0xb, 0x1fffff);
}

void DWCi_Acc_SetFlag_DataType(void *o, s32 v) {
    s32 t = DWCi_Acc_GetFlags(o);
    t &= ~3;
    t |= v;
    DWCi_Acc_SetFlags((s32)o, t);
}

void DWCi_SetBuddyFriendData(void *o) {
    if (((s32 (*)(void *))DWCi_Acc_GetFlag_DataType)(o) == 3) {
        s32 t = DWCi_Acc_GetFlags(o);
        s32 v = 4;
        v |= t;
        DWCi_Acc_SetFlags((s32)o, v);
    }
}

void DWCi_Acc_ClearBuddyFlags(s32 p0) {
    s32 t0 = ((s32 (*)())DWCi_Acc_GetFlags)();
    DWCi_Acc_SetFlags(p0, (t0 & ~0x3c));
}

void DWCi_Acc_SetReverseBuddy(void *o, BOOL on) {
    u32 v;
    if (on) {
        v = DWCi_Acc_GetFlags(o) | 8;
    } else {
        v = DWCi_Acc_GetFlags(o) & ~8;
    }
    DWCi_Acc_SetFlags((s32)o, v);
}

void DWCi_Acc_SetWasMutualBuddy(void *o, BOOL on) {
    u32 v;
    if (on) {
        v = DWCi_Acc_GetFlags(o) | 0x10;
    } else {
        v = DWCi_Acc_GetFlags(o) & ~0x10;
    }
    DWCi_Acc_SetFlags((s32)o, v);
}

void DWCi_Acc_SetBuddyRequestSent(void *o, BOOL on) {
    u32 v;
    if (on) {
        v = DWCi_Acc_GetFlags(o) | 0x20;
    } else {
        v = DWCi_Acc_GetFlags(o) & ~0x20;
    }
    DWCi_Acc_SetFlags((s32)o, v);
}

u64 DWC_Acc_CreateFriendKey(u32 id, u32 key, s32 mode) {
    u8 crc[0x100];
    u8 md5[0x58];
    u8 digest[0x10];
    u32 in[2];
    u32 h;
    in[0] = id;
    in[1] = key;
    switch (mode) {
    case 0:
        MATHi_CRC8InitTable(crc, 7);
        h = MATH_CalcCRC8(crc, in, (void *)8) & 0x7f;
        break;
    case 1:
    default:
        MATH_MD5Init(md5);
        MATH_MD5Update((MATHMD5Context *)md5, in, 8);
        MATH_MD5GetHash((MATHMD5Context *)md5, digest);
        h = (digest[0] >> 1) & 0x7f;
        break;
    }
    return ((u64)h << 32) | id;
}

void DWC_CheckFriendKey(u8 *p0, s32 p1, s32 p2) {
    ((s32 (*)())DWC_Acc_CheckFriendKey)(p1, p2, *(u32 *)((u8 *)p0 + 0x24), 1);
}

BOOL DWC_Acc_CheckFriendKey(u64 v, u32 key, s32 mode) {
    BOOL ret = FALSE;
    if ((s32)(v & 0xffffffff) <= 0) {
        return ret;
    }
    if (DWC_Acc_CreateFriendKey(v & 0xffffffff, key, mode) == v) {
        ret = TRUE;
    }
    return ret;
}

u32 DWC_Acc_FriendKeyToGsProfileId(u64 v, u32 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (DWC_Acc_CheckFriendKey(v, key, i)) {
            return v & 0xffffffff;
        }
    }
    return 0;
}

void DWCi_Acc_U64ToString32(u64 v, s32 bits, char *out) {
    s32 i;
    s32 n = (bits + 4) / 5;
    const s8 *tab = data_0210d338;
    for (i = 0; i < n; i++) {
        *(out + n - 1 - i) = tab[v & 0x1f];
        v >>= 5;
    }
    out[n] = 0;
}

void DWCi_Acc_LoginIdToUserName(void *o, u32 ip, char *out) {
    char a[0x18];
    char b[0x14];
    DWCi_Acc_U64ToString32(DWCi_Acc_GetUserId(o), 0x2b, &a[1]);
    DWCi_Acc_U64ToString32(((u32 (*)(void *))DWCi_Acc_GetPlayerId)(o), 0x20, b);
    OS_SNPrintf(out, 0x15, data_0210d35c, &a[1], (ip >> 24) & 0xff, (ip >> 16) & 0xff, (ip >> 8) & 0xff, ip & 0xff, b);
}

void DWCi_Acc_CreateUserData(DWCUserData *c, u32 x) {
    u8 table[0x400];
    MI_CpuFill8(c, 0, sizeof(*c));
    c->size = sizeof(*c);
    c->gsProfileId = 0;
    c->gameCode = x;
    DWCi_Acc_CreateTempLoginId(((u8 *)&c->tempLoginId));
    DWCi_Acc_SetFlag_DataType(((u8 *)&c->loginId), 0);
    MATHi_CRC32InitTableRev((u32 *)table, 0xedb88320);
    c->crc = MATH_CalcCRC32(table, c, (void *)0x3c);
    c->flags |= 1;
}

void DWCi_Acc_CreateTempLoginId(void *p) {
    DWCAuthId mac;
    u32 buf[8];
    u32 i;
    u64 seed;
    OS_GetLowEntropyData(buf);
    for (i = 1; i < 8; i++) {
        buf[i] = buf[i - 1] ^ buf[i];
    }
    seed = buf[7];
    DWC_Auth_GetId(&mac);
    if (mac.isAuthentic) {
        ((void (*)(void *, u64))DWCi_Acc_SetUserId)(p, mac.userId);
    } else {
        ((void (*)(void *, u64))DWCi_Acc_SetUserId)(p, mac.tempUserId);
    }
    DWCi_Acc_SetPlayerId(p, (seed * 0x5d588b656c078965ULL + 0x269ec3) >> 32);
    DWCi_Acc_SetFlag_DataType(p, 1);
}

BOOL DWCi_Acc_CheckConsoleUserId(void *o) {
    DWCAuthId mac;
    DWC_Auth_GetId(&mac);
    if (mac.isAuthentic) {
        if (DWCi_Acc_GetUserId(o) == mac.userId) {
            return TRUE;
        }
        return FALSE;
    }
    if (DWCi_Acc_GetUserId(o) == mac.tempUserId) {
        return TRUE;
    }
    return FALSE;
}

s32 DWCi_Acc_IsValidLoginId(void) {
    s32 t0 = DWCi_Acc_GetFlag_DataType();
    if (t0 == 1) {
        return 1;
    }
    return 0;
}

void DWCi_Acc_IsAuthentic(s32 p0) {
    ((s32 (*)())DWCi_Acc_IsValidLoginId)(((u8 *)p0 + 0x10));
}

s32 DWC_IsValidFriendData(void) {
    s32 t0 = DWCi_Acc_GetFlag_DataType();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

void DWCi_Acc_IsValidFriendData(void) {
    DWC_IsValidFriendData();
}

void DWC_CreateUserData(s32 p0) {
    s32 t0 = DWCi_GetGameCode();
    DWCi_Acc_CreateUserData((DWCUserData *)p0, t0);
}

BOOL DWC_CheckUserData(UnkStruct_020751f8 *c) {
    u8 table[0x400];
    s32 crc;
    MATHi_CRC32InitTableRev((u32 *)table, 0xedb88320);
    crc = MATH_CalcCRC32(table, c, (void *)0x3c);
    if (crc == c->f3c) {
        return TRUE;
    }
    return FALSE;
}

BOOL DWC_CheckValidConsole(u8 *c) {
    DWCAuthId mac;
    if (!((BOOL (*)(void *))DWCi_Acc_GetFlag_DataType)(c + 0x10)) {
        return TRUE;
    }
    DWC_Auth_GetId(&mac);
    if (!mac.isAuthentic) {
        return FALSE;
    }
    if (DWCi_Acc_GetUserId((const u32 *)(c + 0x10)) == mac.userId) {
        return TRUE;
    }
    return FALSE;
}

BOOL DWC_CheckHasProfile(u8 *o) {
    if (((BOOL (*)(void *))DWCi_Acc_IsValidLoginId)(o + 0x10) && *(s32 *)(o + 0x1c) > 0) {
        return TRUE;
    }
    return FALSE;
}

void DWCi_Acc_SetLoginIdToUserData(DWCUserData *c, const DWCFriendData *id, u32 x) {
    u8 table[0x400];
    c->loginId = *id;
    c->gsProfileId = x;
    MATHi_CRC32InitTableRev((u32 *)table, 0xedb88320);
    c->crc = MATH_CalcCRC32(table, c, (void *)0x3c);
    c->flags |= 1;
}

void DWC_CheckDirtyFlag(void) {
    ((s32 (*)())DWCi_Acc_IsDirty)();
}

BOOL DWCi_Acc_IsDirty(const u8 *o) {
    return (*(u32 *)(o + 0x20) & 1) == 1;
}

void DWC_ClearDirtyFlag(void) {
    ((s32 (*)())DWCi_Acc_ClearDirty)();
}

void DWCi_Acc_ClearDirty(DWCUserData *c) {
    u8 table[0x400];
    c->flags &= ~1;
    MATHi_CRC32InitTableRev((u32 *)table, 0xedb88320);
    c->crc = MATH_CalcCRC32(table, c, (void *)0x3c);
}

u64 DWC_GetFriendKey(void *o) {
    if (((s32 (*)(void *))DWCi_Acc_GetFlag_DataType)(o) == 2) {
        return DWCi_Acc_GetFriendKey(o);
    }
    return 0;
}

s32 DWC_GetGsProfileId(FriendRoster *c, void *p) {
    switch (((s32 (*)(void *))DWCi_Acc_GetFlag_DataType)(p)) {
    case 2:
        return DWC_Acc_FriendKeyToGsProfileId(DWCi_Acc_GetFriendKey(p), c->userData.gameCode);
    case 3:
        return DWCi_Acc_GetGsProfileId(p);
    case 1:
        return -1;
    }
    return 0;
}

u64 DWC_CreateFriendKey(u8 *o) {
    u64 r = 0;
    if (*(u32 *)(o + 0x1c) != 0) {
        r = DWC_Acc_CreateFriendKey((u32)*(void **)(o + 0x1c), *(u32 *)(o + 0x24), 1);
    }
    return r;
}

void DWC_CreateFriendKeyToken(s32 p0, s32 p1, s32 p2) {
    MI_CpuFill8((void *)p0, 0, 0xc);
    DWCi_Acc_SetFriendKey((u8 *)p0, p1, p2);
    DWCi_Acc_SetFlag_DataType((void *)p0, 2);
}

void DWC_CreateExchangeToken(FriendRoster *c, DWCFriendData *id) {
    MI_CpuFill8(id, 0, sizeof(*id));
    if (((BOOL (*)(FriendRoster *))DWCi_Acc_IsAuthentic)(c)) {
        DWCi_Acc_SetGsProfileId((u8 *)id, c->userData.gsProfileId);
        DWCi_Acc_SetFlag_DataType(id, 3);
        return;
    }
    *id = c->userData.tempLoginId;
}

void DWC_SetGsProfileId(s32 p0, s32 p1) {
    MI_CpuFill8((void *)p0, 0, 0xc);
    DWCi_Acc_SetGsProfileId((u8 *)p0, p1);
    DWCi_Acc_SetFlag_DataType((void *)p0, 3);
}

void DWC_LoginIdToUserName(u8 *p0, s32 p1, s32 p2) {
    DWCi_Acc_LoginIdToUserName((void *)p1, *(u32 *)((u8 *)p0 + 0x24), (char *)p2);
}

BOOL DWC_IsEqualFriendData(void *a, void *b) {
    s32 t = ((s32 (*)(void *))DWCi_Acc_GetFlag_DataType)(a);
    if (t != ((s32 (*)(void *))DWCi_Acc_GetFlag_DataType)(b)) {
        return FALSE;
    }
    if (t == 3) {
        if (DWCi_Acc_GetGsProfileId(a) == DWCi_Acc_GetGsProfileId(b)) {
            return TRUE;
        }
        return FALSE;
    }
    if (t == 1) {
        if (DWCi_Acc_GetUserId(a) == DWCi_Acc_GetUserId(b) && DWCi_Acc_GetPlayerId(a) == DWCi_Acc_GetPlayerId(b)) {
            return TRUE;
        }
        return FALSE;
    }
    if (t == 2) {
        if (DWCi_Acc_GetFriendKey(a) == DWCi_Acc_GetFriendKey(b)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset


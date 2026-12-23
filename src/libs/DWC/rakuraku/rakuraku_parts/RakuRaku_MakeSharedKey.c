// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"

typedef struct Mac_02079c8c Mac_02079c8c;
typedef struct UnkStruct_0210d514_RakuRaku_MakeSharedKey UnkStruct_0210d514_RakuRaku_MakeSharedKey;

struct Mac_02079c8c {
    u8 b[6];
};

struct UnkStruct_0210d514_RakuRaku_MakeSharedKey {
    u8 *x0;
    s32 x4;
};

#pragma thumb on

BOOL RakuRaku_MakeSharedKey(RakuRakuSharedKey *key)
{
    char s1[0x20];
    Mac_02079c8c ap;
    Mac_02079c8c own;
    char s2[0x20];

    __memcpy(&(*(Tag_02079c8c *)&key->tag), &data_0210d5d4, sizeof((*(Tag_02079c8c *)&key->tag)));
    __memcpy(&ap, &sRakuRakuApBssid, sizeof(ap));
    ap.b[0] &= 0xfd;
    ((BOOL (*)(Mac_02079c8c *))RakuRaku_GetMacAddress)(&own);
    __memcpy(&sRakuRakuOwnMac, &own, sizeof(own));
    if (memcmp(&ap, &own, sizeof(own)) <= 0) {
        __memcpy(&(*(Mac_02079c8c *)&key->higherMac), &own, sizeof(own));
        __memcpy(&(*(Mac_02079c8c *)&key->lowerMac), &ap, sizeof(ap));
    } else {
        __memcpy(&(*(Mac_02079c8c *)&key->higherMac), &ap, sizeof(ap));
        __memcpy(&(*(Mac_02079c8c *)&key->lowerMac), &own, sizeof(own));
    }
    if ((*(UnkStruct_0210d514_RakuRaku_MakeSharedKey *)&sRakuRakuConfig).x4 != 0) {
        RakuRaku_MacToString(s1, own.b);
        RakuRaku_MacToString(s2, ap.b);
    }
    return TRUE;
}

#pragma thumb reset

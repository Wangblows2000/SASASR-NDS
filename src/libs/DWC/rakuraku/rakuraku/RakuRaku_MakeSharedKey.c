// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} Mac_02079c8c;

typedef struct {
    u8 b[4];
} Tag_02079c8c;

typedef struct {
    Mac_02079c8c lo;
    Mac_02079c8c hi;
    Tag_02079c8c tag;
} Key_02079c8c;

typedef struct {
    u8 *x0;
    s32 x4;
} UnkStruct_0210d514;

extern const Tag_02079c8c data_0210d5d4;
extern Mac_02079c8c sRakuRakuApBssid;
extern Mac_02079c8c sRakuRakuOwnMac;
extern UnkStruct_0210d514 sRakuRakuConfig;

void *__memcpy(void *, const void *, unsigned long);
BOOL RakuRaku_GetMacAddress(Mac_02079c8c *mac);
int memcmp(const void *a, const void *b, u32 n);
int RakuRaku_MacToString(char *buf, const u8 *mac);

BOOL RakuRaku_MakeSharedKey(Key_02079c8c *key)
{
    char s1[0x20];
    Mac_02079c8c ap;
    Mac_02079c8c own;
    char s2[0x20];

    __memcpy(&key->tag, &data_0210d5d4, sizeof(key->tag));
    __memcpy(&ap, &sRakuRakuApBssid, sizeof(ap));
    ap.b[0] &= 0xfd;
    RakuRaku_GetMacAddress(&own);
    __memcpy(&sRakuRakuOwnMac, &own, sizeof(own));
    if (memcmp(&ap, &own, sizeof(own)) <= 0) {
        __memcpy(&key->lo, &own, sizeof(own));
        __memcpy(&key->hi, &ap, sizeof(ap));
    } else {
        __memcpy(&key->lo, &ap, sizeof(ap));
        __memcpy(&key->hi, &own, sizeof(own));
    }
    if (sRakuRakuConfig.x4 != 0) {
        RakuRaku_MacToString(s1, own.b);
        RakuRaku_MacToString(s2, ap.b);
    }
    return TRUE;
}

#pragma thumb reset

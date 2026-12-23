#include <nitro/types.h>

#pragma thumb on

extern u8 data_021136c4[];

s32 ServerSizeForFlags(u8 flags);
BOOL AllKeysPresent(void *c, u8 *buf, s32 len);
BOOL FullRulesPresent(u8 *buf, s32 len);
s32 memcmp(const void *a, const void *b, u32 n);
void ParseServerIPPort(void *c, u8 *buf, s32 len, s32 *x, u16 *id);
void *SBAllocServer(void *c, s32 x, u16 id);
BOOL SBIsNullServer(void *r);
s32 ParseServer(void *c, void *r, u8 *buf, s32 len, s32 flag);
void SBServerListAppendServer(void *c, void *r);

s32 IncomingServerParse(void *c, u8 *buf, s32 len) {
    s32 x;
    u16 id;
    s32 hlen;
    u8 flags;
    void *r;
    s32 ret;

    if (len < 1) {
        return 0;
    }
    flags = buf[0];
    hlen = ServerSizeForFlags(flags);
    if (len < hlen) {
        return 0;
    }
    if ((flags & 0x40) && !AllKeysPresent(c, buf + hlen, len - hlen)) {
        return 0;
    }
    if ((flags & 0x80) && !FullRulesPresent(buf + hlen, len - hlen)) {
        return 0;
    }
    if (memcmp(buf + 1, data_021136c4, 4) == 0) {
        return -1;
    }
    ParseServerIPPort(c, buf, len, &x, &id);
    r = SBAllocServer(c, x, id);
    if (SBIsNullServer(r)) {
        return -2;
    }
    ret = ParseServer(c, r, buf, len, 1);
    SBServerListAppendServer(c, r);
    return ret;
}

#pragma thumb reset

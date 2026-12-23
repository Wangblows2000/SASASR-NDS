#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const char *name;
    s32 type;
} UnkKey_020b40f8;

typedef struct {
    u8 pad0[8];
    void *keys;
    u8 padc[0x84 - 0xc];
    const char *strs[0x100];
    u8 pad484[0x6ac - 0x484];
    u16 port;
} UnkStruct_020b40f8;

void SBServerSetFlags(void *s, s32 flags);
void SBServerSetPrivateAddr(void *s, u32 ip, u16 port);
void SBServerSetICMPIP(void *s, u32 ip);
void SBServerSetState(void *s, u8 st);
u8 SBServerGetState(void *s);
void SBServerAddIntKeyValue(void *s, const char *key, s32 v);
void SBServerAddKeyValue(void *s, const char *key, const char *v);
s32 ArrayLength(void *arr);
void *ArrayNth(void *arr, s32 i);
u32 strlen(const char *s);

s32 ParseServer(UnkStruct_020b40f8 *c, void *srv, char *data, s32 len, s32 usestrs) {
    u32 ip;
    u16 sv;
    u16 port;
    s32 i;
    s32 count;
    s32 orig;
    u8 flags;
    UnkKey_020b40f8 *k;
    s32 idx;
    s32 n;
    char *key;

    flags = data[0];
    orig = len;
    SBServerSetFlags(srv, flags);
    data += 5;
    len -= 5;
    if (flags & 0x10) {
        data += 2;
        len -= 2;
    }
    if (flags & 2) {
        __memcpy(&ip, data, 4);
        data += 4;
        len -= 4;
    } else {
        ip = 0;
    }
    if (flags & 0x20) {
        __memcpy(&port, data, 2);
        data += 2;
        len -= 2;
    } else {
        port = c->port;
    }
    SBServerSetPrivateAddr(srv, ip, port);
    if (flags & 8) {
        __memcpy(&ip, data, 4);
        data += 4;
        len -= 4;
        SBServerSetICMPIP(srv, ip);
    }
    if (flags & 0x40) {
        count = ArrayLength(c->keys);
        for (i = 0; i < count; i++) {
            k = (UnkKey_020b40f8 *)ArrayNth(c->keys, i);
            switch (k->type) {
            case 1:
                SBServerAddIntKeyValue(srv, k->name, (u8)*data);
                data++;
                len--;
                break;
            case 2:
                __memcpy(&sv, data, 2);
                SBServerAddIntKeyValue(srv, k->name, (u16)((u8)(sv >> 8) | ((sv << 8) & 0xff00)));
                data += 2;
                len -= 2;
                break;
            case 0:
                if (usestrs) {
                    idx = (u8)*data;
                    data++;
                    len--;
                } else {
                    idx = 0xff;
                }
                if (idx == 0xff) {
                    SBServerAddKeyValue(srv, k->name, data);
                    n = strlen(data) + 1;
                    data += n;
                    len -= n;
                } else {
                    SBServerAddKeyValue(srv, k->name, c->strs[idx]);
                }
                break;
            }
        }
        SBServerSetState(srv, SBServerGetState(srv) | 1);
    }
    if (flags & 0x80) {
        while (*data != 0 && len > 0) {
            key = data;
            n = strlen(data) + 1;
            data += n;
            len -= n;
            SBServerAddKeyValue(srv, key, data);
            n = strlen(data) + 1;
            data += n;
            len -= n;
        }
        len--;
        SBServerSetState(srv, SBServerGetState(srv) | 2);
    }
    n = SBServerGetState(srv);
    if (!(flags & 0xc0) && ((n & 1) || (n & 2))) {
        SBServerSetState(srv, n & 0xfc);
    }
    return orig - len;
}

#pragma thumb reset

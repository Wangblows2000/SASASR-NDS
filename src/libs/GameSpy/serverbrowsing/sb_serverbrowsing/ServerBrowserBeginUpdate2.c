#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[0x2c];
    u32 f40;
    u32 pad44[2];
    s32 f4c;
    u8 pad50[0x7d8];
    u32 f828;
} UnkStruct_020b30ac;

extern char *qr2_registered_key_list[];
extern char data_0211368c[];
s32 strlen(const char *s);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void SBQueryEngineAddQueryKey(UnkStruct_020b30ac *m, u8 key);
s32 SBServerListConnectAndQuery(void *p, const char *buf, u32 x, u32 y, u32 z);
void msleep(s32 ms);
s32 ServerBrowserThink(UnkStruct_020b30ac *m);

s32 ServerBrowserBeginUpdate2(UnkStruct_020b30ac *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 y, u32 z) {
    char buf[0x100] = {0};
    s32 i;
    s32 len;
    s32 r;
    char *s;
    m->f828 = b;
    len = 0;
    m->f40 = 0;
    for (i = 0; i < nkeys; i++) {
        s = qr2_registered_key_list[keys[i]];
        if (len + strlen(s) + 1 >= 0x100) {
            break;
        }
        len += OS_SPrintf(buf + len, data_0211368c, s);
        SBQueryEngineAddQueryKey(m, keys[i]);
    }
    r = SBServerListConnectAndQuery(&m->f4c, buf, x, y, z);
    if (r == 0 && !async) {
        while (m->f4c == 3 || (m->f10 > 0 && r == 0)) {
            msleep(10);
            r = ServerBrowserThink(m);
        }
    }
    return r;
}

#pragma thumb reset

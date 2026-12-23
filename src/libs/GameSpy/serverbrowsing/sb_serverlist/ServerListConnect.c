#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b3a00;

typedef struct {
    u8 b[4];
} UnkB4_020b3a00;

typedef struct {
    u8 pad0[0xc];
    u32 **addrList;
} UnkHost_020b3a00;

typedef struct {
    u8 pad0[0xc];
    char fc[0x6a8];
    s32 f6b4;
} UnkStruct_020b3a00;

typedef struct {
    char *host;
} UnkGlobal_020b3a00;

extern UnkGlobal_020b3a00 SBOverrideMasterServer;
extern char data_021136a8[];

s32 StringHash_sb_serverlist(char *s, s32 n);
char *strcpy(char *dst, const char *src);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
u32 inet_addr(const char *s);
UnkHost_020b3a00 *SOC_GetHostByName(const char *s);
s32 socket(s32 a, s32 b, s32 c);
s32 connect(s32 sock, UnkAddr_020b3a00 *sa, s32 len);
void closesocket(s32 sock);

s32 ServerListConnect(UnkStruct_020b3a00 *c) {
    char host[0x80];
    UnkAddr_020b3a00 sa;
    s32 n;
    UnkHost_020b3a00 *he;

    n = StringHash_sb_serverlist(c->fc, 0x14);
    if (SBOverrideMasterServer.host != NULL) {
        strcpy(host, SBOverrideMasterServer.host);
    } else {
        OS_SPrintf(host, data_021136a8, c->fc, n);
    }
    sa.family = 2;
    sa.port = 0xee70;
    sa.addr = inet_addr(host);
    if (sa.addr == -1) {
        he = SOC_GetHostByName(host);
        if (he == NULL) {
            return 2;
        }
        {
            u8 *d = (u8 *)&sa.addr;
            u8 *src = (u8 *)he->addrList[0];
            d[0] = src[0];
            d[1] = src[1];
            d[2] = src[2];
            d[3] = src[3];
        }
    }
    if (c->f6b4 == -1) {
        c->f6b4 = socket(2, 1, 0);
        if (c->f6b4 == -1) {
            return 1;
        }
    }
    if (connect(c->f6b4, &sa, 8) != 0) {
        closesocket(c->f6b4);
        c->f6b4 = -1;
        return 3;
    }
    return 0;
}

#pragma thumb reset

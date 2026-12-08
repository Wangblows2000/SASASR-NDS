#include <nitro/types.h>
#include "w34/avail.h"

#pragma thumb on

extern char data_02120e64[];
extern char data_02120ea4[];
extern char data_0210f1a0[];

char *func_020e37a0(char *dst, const char *src);
u32 func_020e378c(const char *s);
void *func_020e1294(void *dst, const void *src, u32 n);
void func_0209c190(void);
s32 func_020d680c(char *dst, const char *fmt, ...);
BOOL func_0209c6b0(const char *host, s32 port, W34SockAddr *sa);
s32 func_0209bd00(s32 domain, s32 type, s32 proto);
void func_0209c6f8(void);

void func_0209c728(const char *gamename) {
    char buf[0x40];
    char c;
    u32 len;
    func_020e37a0(data_02120e64, gamename);
    data_02120ee4.sock = -1;
    func_0209c190();
    c = data_02120ea4[0];
    if (c == 0) {
        func_020d680c(buf, data_0210f1a0, gamename);
    }
    if (func_0209c6b0(c != 0 ? data_02120ea4 : buf, 0x6cfc, &data_02120ee8)) {
        data_02120ee4.sock = func_0209bd00(2, 2, 0);
        if (data_02120ee4.sock != -1) {
            data_02120ee4.pkt[0] = 9;
            len = func_020e378c(gamename);
            func_020e1294(data_02120ef5, gamename, len + 1);
            data_02120ee4.pktLen = len + 6;
            func_0209c6f8();
            data_02120ee4.tries = 0;
        }
    }
}

#pragma thumb reset

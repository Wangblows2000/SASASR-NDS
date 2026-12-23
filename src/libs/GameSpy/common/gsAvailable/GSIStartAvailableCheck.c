#include <nitro/types.h>
#include "w34/avail.h"

#pragma thumb on

extern char __GSIACGamename[];
extern char GSIACHostname[];
extern char data_0210f1a0[];

char *strcpy(char *dst, const char *src);
u32 strlen(const char *s);
void *memcpy(void *dst, const void *src, u32 n);
void SocketStartUp(void);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
BOOL get_sockaddrin(const char *host, s32 port, W34SockAddr *sa);
s32 socket(s32 domain, s32 type, s32 proto);
void SendPacket_gsAvailable(void);

void GSIStartAvailableCheck(const char *gamename) {
    char buf[0x40];
    char c;
    u32 len;
    strcpy(__GSIACGamename, gamename);
    sAC_gsAvailable.sock = -1;
    SocketStartUp();
    c = GSIACHostname[0];
    if (c == 0) {
        OS_SPrintf(buf, data_0210f1a0, gamename);
    }
    if (get_sockaddrin(c != 0 ? GSIACHostname : buf, 0x6cfc, &data_02120ee8)) {
        sAC_gsAvailable.sock = socket(2, 2, 0);
        if (sAC_gsAvailable.sock != -1) {
            sAC_gsAvailable.pkt[0] = 9;
            len = strlen(gamename);
            memcpy(data_02120ef5, gamename, len + 1);
            sAC_gsAvailable.pktLen = len + 6;
            SendPacket_gsAvailable();
            sAC_gsAvailable.tries = 0;
        }
    }
}

#pragma thumb reset

#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

extern char data_02110aa8[];
extern char data_02110abc[];
extern char data_021109b0[];
extern char data_021109f0[];
extern char data_02110ac0[];
extern char data_02110ac4[];
extern char data_02110ac8[];
extern char data_02110acc[];
extern char data_02110998[];
extern char data_02110adc[];
extern char data_02110aec[];
extern char data_02110af8[];
extern char data_02110b04[];
extern char data_02110b14[];
extern char data_02110b24[];
extern char data_02110b34[];
extern char data_02110b48[];
extern char data_02110a08[];
extern char data_02110a10[];
extern char data_02110a18[];
extern char data_02110a20[];
extern char data_02110a28[];
extern char data_02110a30[];
extern char data_02110a38[];
extern char data_02110b58[];

void OS_SPrintf(char *dst, const char *fmt, ...);
s32 gpiSendLocalInfo(W97Conn **c, const char *key, const char *val);
s32 gpiSendUserInfo(W97Conn **c, const char *key, const char *val);

s32 gpiSetInfoi(W97Conn **conn, s32 key, s32 val) {
    char buf[0x10];
    s32 r;

    switch (key) {
    case 0x708:
        if (val < 0) {
            gpiSetErrorString(conn, data_02110aa8);
            return 2;
        }
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_021109b0, buf);
        if (r != 0)
            return r;
        break;
    case 0x70b:
        switch (val) {
        case 0x500:
            r = gpiSendLocalInfo(conn, data_021109f0, data_02110ac0);
            if (r != 0)
                return r;
            break;
        case 0x501:
            r = gpiSendLocalInfo(conn, data_021109f0, data_02110ac4);
            if (r != 0)
                return r;
            break;
        case 0x502:
            r = gpiSendLocalInfo(conn, data_021109f0, data_02110ac8);
            if (r != 0)
                return r;
            break;
        default:
            gpiSetErrorString(conn, data_02110acc);
            return 2;
        }
        break;
    case 0x706:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110998, buf);
        if (r != 0)
            return r;
        break;
    case 0x70c:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo(conn, data_02110adc, buf);
        if (r != 0)
            return r;
        break;
    case 0x70d:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo(conn, data_02110aec, buf);
        if (r != 0)
            return r;
        break;
    case 0x70e:
        OS_SPrintf(buf, data_02110abc, val / 16);
        r = gpiSendUserInfo(conn, data_02110af8, buf);
        if (r != 0)
            return r;
        break;
    case 0x710:
        OS_SPrintf(buf, data_02110abc, val / 4);
        r = gpiSendUserInfo(conn, data_02110b04, buf);
        if (r != 0)
            return r;
        break;
    case 0x712:
        OS_SPrintf(buf, data_02110abc, val / 4);
        r = gpiSendUserInfo(conn, data_02110b14, buf);
        if (r != 0)
            return r;
        break;
    case 0x713:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo(conn, data_02110b24, buf);
        if (r != 0)
            return r;
        break;
    case 0x714:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo(conn, data_02110b34, buf);
        if (r != 0)
            return r;
        break;
    case 0x715:
        if (val != 0)
            val = 1;
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo(conn, data_02110b48, buf);
        if (r != 0)
            return r;
        break;
    case 0x718:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a08, buf);
        if (r != 0)
            return r;
        break;
    case 0x719:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a10, buf);
        if (r != 0)
            return r;
        break;
    case 0x71a:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a18, buf);
        if (r != 0)
            return r;
        break;
    case 0x71b:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a20, buf);
        if (r != 0)
            return r;
        break;
    case 0x71c:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a28, buf);
        if (r != 0)
            return r;
        break;
    case 0x71d:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a30, buf);
        if (r != 0)
            return r;
        break;
    case 0x71e:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo(conn, data_02110a38, buf);
        if (r != 0)
            return r;
        break;
    default:
        gpiSetErrorString(conn, data_02110b58);
        return 2;
    }
    return 0;
}

#pragma thumb reset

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

void func_020d680c(char *dst, const char *fmt, ...);
s32 func_020a7a60(W97Conn **c, const char *key, const char *val);
s32 func_020a7a8c(W97Conn **c, const char *key, const char *val);

s32 func_020a7ab8(W97Conn **conn, s32 key, s32 val) {
    char buf[0x10];
    s32 r;

    switch (key) {
    case 0x708:
        if (val < 0) {
            func_020abe88(conn, data_02110aa8);
            return 2;
        }
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_021109b0, buf);
        if (r != 0)
            return r;
        break;
    case 0x70b:
        switch (val) {
        case 0x500:
            r = func_020a7a60(conn, data_021109f0, data_02110ac0);
            if (r != 0)
                return r;
            break;
        case 0x501:
            r = func_020a7a60(conn, data_021109f0, data_02110ac4);
            if (r != 0)
                return r;
            break;
        case 0x502:
            r = func_020a7a60(conn, data_021109f0, data_02110ac8);
            if (r != 0)
                return r;
            break;
        default:
            func_020abe88(conn, data_02110acc);
            return 2;
        }
        break;
    case 0x706:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110998, buf);
        if (r != 0)
            return r;
        break;
    case 0x70c:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a8c(conn, data_02110adc, buf);
        if (r != 0)
            return r;
        break;
    case 0x70d:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a8c(conn, data_02110aec, buf);
        if (r != 0)
            return r;
        break;
    case 0x70e:
        func_020d680c(buf, data_02110abc, val / 16);
        r = func_020a7a8c(conn, data_02110af8, buf);
        if (r != 0)
            return r;
        break;
    case 0x710:
        func_020d680c(buf, data_02110abc, val / 4);
        r = func_020a7a8c(conn, data_02110b04, buf);
        if (r != 0)
            return r;
        break;
    case 0x712:
        func_020d680c(buf, data_02110abc, val / 4);
        r = func_020a7a8c(conn, data_02110b14, buf);
        if (r != 0)
            return r;
        break;
    case 0x713:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a8c(conn, data_02110b24, buf);
        if (r != 0)
            return r;
        break;
    case 0x714:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a8c(conn, data_02110b34, buf);
        if (r != 0)
            return r;
        break;
    case 0x715:
        if (val != 0)
            val = 1;
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a8c(conn, data_02110b48, buf);
        if (r != 0)
            return r;
        break;
    case 0x718:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a08, buf);
        if (r != 0)
            return r;
        break;
    case 0x719:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a10, buf);
        if (r != 0)
            return r;
        break;
    case 0x71a:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a18, buf);
        if (r != 0)
            return r;
        break;
    case 0x71b:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a20, buf);
        if (r != 0)
            return r;
        break;
    case 0x71c:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a28, buf);
        if (r != 0)
            return r;
        break;
    case 0x71d:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a30, buf);
        if (r != 0)
            return r;
        break;
    case 0x71e:
        func_020d680c(buf, data_02110abc, val);
        r = func_020a7a60(conn, data_02110a38, buf);
        if (r != 0)
            return r;
        break;
    default:
        func_020abe88(conn, data_02110b58);
        return 2;
    }
    return 0;
}

#pragma thumb reset

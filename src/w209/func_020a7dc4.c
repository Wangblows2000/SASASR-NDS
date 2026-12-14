#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

extern char data_02110b68[];
extern char data_02110960[];
extern char data_02110968[];
extern char data_02110978[];
extern char data_02110b78[];
extern char data_02110980[];
extern char data_0211098c[];
extern char data_021109a4[];
extern char data_021109b0[];
extern char data_02110b88[];
extern char data_021109bc[];
extern u8 data_02102ddc[];
extern u8 data_02110ac0[];
extern u8 data_02110ac4[];
extern u8 data_02110ac8[];
extern char data_021109f0[];
extern char data_02110998[];
extern char data_02110ba0[];
extern char data_02110bb4[];
extern char data_02110bc8[];
extern char data_02110a00[];
extern char data_02110a08[];
extern char data_02110a10[];
extern char data_02110a18[];
extern char data_02110a20[];
extern char data_02110a28[];
extern char data_02110a30[];
extern char data_02110a38[];
extern char data_02110b58[];

void func_020abc04(char *dst, const char *src, u32 n);
void func_0209c164(char *s);
void func_020abe98(const char *s, char *out);
u32 func_020e378c(const char *s);
s32 func_020a7a60(W97Conn **c, const char *key, const char *val);
s32 func_020a7a8c(W97Conn **c, const char *key, const char *val);
s32 func_020a7ab8(W97Conn **conn, s32 key, s32 val);


s32 func_020a7dc4(W97Conn **conn, s32 info, const char *value) {
    char buf[0x101];
    char tmp[0x2d];
    char *c = (char *)*conn;
    int sex;
    s32 r;

    if (value == NULL) {
        func_020abe88(conn, data_02110b68);
        return 2;
    }

    switch (info) {
    case 0x700:
        if (value[0] == '\0') {
            func_020abe88(conn, data_02110b68);
            return 2;
        }
        func_020abc04(buf, value, 0x1f);
        func_020abc04(c + 0x110, buf, 0x1f);
        r = func_020a7a60(conn, data_02110960, buf);
        if (r != 0)
            return r;
        break;
    case 0x701:
        if (value[0] == '\0') {
            func_020abe88(conn, data_02110b68);
            return 2;
        }
        func_020abc04(buf, value, 0x15);
        func_020abc04(c + 0x12f, buf, 0x15);
        r = func_020a7a60(conn, data_02110968, buf);
        if (r != 0)
            return r;
        break;
    case 0x702:
        if (value[0] == '\0') {
            func_020abe88(conn, data_02110b68);
            return 2;
        }
        func_020abc04(buf, value, 0x33);
        func_0209c164(buf);
        func_020abc04(c + 0x144, buf, 0x33);
        r = func_020a7a8c(conn, data_02110978, buf);
        if (r != 0)
            return r;
        break;
    case 0x703:
        if (value[0] == '\0') {
            func_020abe88(conn, data_02110b68);
            return 2;
        }
        func_020abc04(buf, value, 0x1f);
        func_020abc04(c + 0x177, buf, 0x1f);
        func_020abe98(c + 0x177, tmp);
        r = func_020a7a8c(conn, data_02110b78, tmp);
        if (r != 0)
            return r;
        break;
    case 0x704:
        func_020abc04(buf, value, 0x1f);
        r = func_020a7a60(conn, data_02110980, buf);
        if (r != 0)
            return r;
        break;
    case 0x705:
        func_020abc04(buf, value, 0x1f);
        r = func_020a7a60(conn, data_0211098c, buf);
        if (r != 0)
            return r;
        break;
    case 0x707:
        func_020abc04(buf, value, 0x4c);
        r = func_020a7a60(conn, data_021109a4, buf);
        if (r != 0)
            return r;
        break;
    case 0x708:
        func_020abc04(buf, value, 0xb);
        r = func_020a7a60(conn, data_021109b0, buf);
        if (r != 0)
            return r;
        break;
    case 0x709:
        if (func_020e378c(value) != 2) {
            func_020abe88(conn, data_02110b88);
            return 2;
        }
        func_020abc04(buf, value, 3);
        r = func_020a7a60(conn, data_021109bc, buf);
        if (r != 0)
            return r;
        break;
    case 0x70b:
        sex = value[0];
        if (sex >= 0 && sex < 0x80)
            sex = data_02102ddc[sex];
        if ((char)sex == 'M') {
            u8 *w = (u8 *)buf;
            const u8 *q = (const u8 *)data_02110ac0;
            w[0] = q[0];
            w[1] = q[1];
        } else if ((char)sex == 'F') {
            u8 *w = (u8 *)buf;
            const u8 *q = (const u8 *)data_02110ac4;
            w[0] = q[0];
            w[1] = q[1];
        } else {
            u8 *w = (u8 *)buf;
            const u8 *q = (const u8 *)data_02110ac8;
            w[0] = q[0];
            w[1] = q[1];
        }
        r = func_020a7a60(conn, data_021109f0, buf);
        if (r != 0)
            return r;
        break;
    case 0x706:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110998, buf);
        if (r != 0)
            return r;
        break;
    case 0x70d:
        r = func_020a7ab8(conn, 0x70d, func_020e49ac(value));
        if (r != 0)
            return r;
        break;
    case 0x70e:
        r = func_020a7ab8(conn, 0x70e, func_020e49ac(value));
        if (r != 0)
            return r;
        break;
    case 0x70f:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110ba0, buf);
        if (r != 0)
            return r;
        break;
    case 0x710:
        r = func_020a7ab8(conn, 0x710, func_020e49ac(value));
        if (r != 0)
            return r;
        break;
    case 0x711:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110bb4, buf);
        if (r != 0)
            return r;
        break;
    case 0x712:
        r = func_020a7ab8(conn, 0x712, func_020e49ac(value));
        if (r != 0)
            return r;
        break;
    case 0x714:
        r = func_020a7ab8(conn, 0x714, func_020e49ac(value));
        if (r != 0)
            return r;
        break;
    case 0x715:
        r = func_020a7ab8(conn, 0x715, func_020e49ac(value));
        if (r != 0)
            return r;
        break;
    case 0x716:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110bc8, buf);
        if (r != 0)
            return r;
        break;
    case 0x717:
        func_020abc04(buf, value, 0x33);
        r = func_020a7a60(conn, data_02110a00, buf);
        if (r != 0)
            return r;
        break;
    case 0x718:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110a08, buf);
        if (r != 0)
            return r;
        break;
    case 0x719:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110a10, buf);
        if (r != 0)
            return r;
        break;
    case 0x71a:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110a18, buf);
        if (r != 0)
            return r;
        break;
    case 0x71b:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110a20, buf);
        if (r != 0)
            return r;
        break;
    case 0x71c:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110a28, buf);
        if (r != 0)
            return r;
        break;
    case 0x71d:
        func_020abc04(buf, value, 0x100);
        r = func_020a7a60(conn, data_02110a30, buf);
        if (r != 0)
            return r;
        break;
    case 0x71e:
        func_020abc04(buf, value, 0x100);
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

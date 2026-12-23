#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    u8 pad0[0x110];
    char nick[0x1f];    /* 0x110 */
    char uniq[0x15];    /* 0x12f */
    char email[0x33];   /* 0x144 */
    char pass[0x2d];    /* 0x177 */
    u8 pad1a4[0x1a4 - 0x1a4];
    s32 f1a4;           /* 0x1a4 */
    u8 pad1a8[0x210 - 0x1a8];
    W97Buf out;         /* 0x210 */
    u8 pad220[0x608 - 0x220];
    s32 f608;           /* 0x608 */
    s32 f60c;           /* 0x60c */
} Conn_020a67e4;

typedef struct {
    u8 pad0[0x2c2];
    char f2c2[0x40];    /* 0x2c2 */
} Req_020a67e4;

extern char data_021107d8[];
extern char data_021107e4[];
extern char data_021107ec[];
extern char data_021107f4[];
extern char data_02110788[];
extern char data_02110794[];
extern char __GSIACGamename[];
extern char data_021107a0[];
extern char data_02110728[];
extern char data_02110804[];
extern char data_0211075c[];
extern char data_021107c8[];
extern char data_021107d0[];

void gpiEncodeString(const char *in, char *out);
u32 strlen(const char *s);
void Util_RandSeed(u32 seed);
s32 Util_RandInt(s32 lo, s32 hi);
void B64Encode(const char *in, char *out, s32 len, s32 mode);

s32 gpiSendNewuser(Conn_020a67e4 **conn, Req_020a67e4 *r) {
    char tmp[0x41];
    char enc[0x5a];
    char pass[0x2d];
    Conn_020a67e4 *o = *conn;
    u32 len;
    u32 i;

    gpiEncodeString(o->pass, pass);
    gpiAppendStringToBuffer(conn, &o->out, data_021107d8);
    gpiAppendStringToBuffer(conn, &o->out, data_021107e4);
    gpiAppendStringToBuffer(conn, &o->out, o->email);
    gpiAppendStringToBuffer(conn, &o->out, data_021107ec);
    gpiAppendStringToBuffer(conn, &o->out, o->nick);
    gpiAppendStringToBuffer(conn, &o->out, data_021107f4);
    gpiAppendStringToBuffer(conn, &o->out, pass);
    gpiAppendStringToBuffer(conn, &o->out, data_02110788);
    gpiAppendIntToBuffer(conn, &o->out, o->f608);
    gpiAppendStringToBuffer(conn, &o->out, data_02110794);
    gpiAppendStringToBuffer(conn, &o->out, __GSIACGamename);
    gpiAppendStringToBuffer(conn, &o->out, data_021107a0);
    gpiAppendIntToBuffer(conn, &o->out, o->f60c);
    gpiAppendStringToBuffer(conn, &o->out, data_02110728);
    gpiAppendStringToBuffer(conn, &o->out, o->uniq);
    if (r->f2c2[0] != '\0') {
        len = strlen(r->f2c2);
        Util_RandSeed(0x79707367);
        for (i = 0; i < len; i++)
            tmp[i] = r->f2c2[i] ^ (char)Util_RandInt(0, 0xff);
        tmp[i] = 0;
        B64Encode(tmp, enc, len, 1);
        gpiAppendStringToBuffer(conn, &o->out, data_02110804);
        gpiAppendStringToBuffer(conn, &o->out, enc);
    }
    gpiAppendStringToBuffer(conn, &o->out, data_0211075c);
    gpiAppendIntToBuffer(conn, &o->out, o->f1a4);
    gpiAppendStringToBuffer(conn, &o->out, data_021107c8);
    gpiAppendStringToBuffer(conn, &o->out, data_021107d0);
    return 0;
}

#pragma thumb reset

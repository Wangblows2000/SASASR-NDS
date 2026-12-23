#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    s32 err;                /* 0x3c */
    u8 pad40[0xa0 - 0x40];
    char *buf;              /* 0xa0 */
    u8 padA4[0x10c - 0xa4];
    s32 major;              /* 0x10c */
    s32 minor;              /* 0x110 */
    s32 code;               /* 0x114 */
    s32 msgPos;             /* 0x118 */
    u8 pad11C[0x120 - 0x11c];
    s32 failed;             /* 0x120 */
} UnkConn_020a26b0;

extern char data_0210fe14[];
extern u16 __ctype_mapC[];

s32 STD_TSScanf(const char *s, const char *fmt, ...);

static inline s32 IsSpace(s32 ch) {
    s32 bad = 1;
    if (ch >= 0 && ch < 0x80) {
        bad = 0;
    }
    return bad ? 0 : (__ctype_mapC[ch] & 0x100);
}

BOOL ghiParseStatus(UnkConn_020a26b0 *c) {
    s32 major;
    s32 minor;
    s32 code;
    s32 n;
    s32 ch;
    if (STD_TSScanf(c->buf, data_0210fe14, &major, &minor, &code, &n) != 3 || major < 1 || code < 100 || code >= 600) {
        c->failed = 1;
        c->err = 7;
        return FALSE;
    }
    while ((ch = c->buf[n]) != 0 && IsSpace(ch) != 0) {
        n++;
    }
    c->major = major;
    c->minor = minor;
    c->code = code;
    c->msgPos = n;
    return TRUE;
}

#pragma thumb reset

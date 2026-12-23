#ifndef W96_HREQ_H
#define W96_HREQ_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W96Buf {
    void *conn;         /* 0x00 */
    char *data;         /* 0x04 */
    s32 cap;            /* 0x08 */
    s32 len;            /* 0x0c */
    s32 pos;            /* 0x10 */
    s32 growBy;         /* 0x14 */
    s32 fixed;          /* 0x18 */
    s32 unk1C;          /* 0x1c */
    s32 readOnly;       /* 0x20 */
} W96Buf;

/* HTTP request object (same object as W66Conn), wider field view */
typedef struct W96HReq {
    u8 pad0[0xc];
    s32 method;             /* 0x0c */
    s32 state;              /* 0x10 */
    char *url;              /* 0x14 */
    char *host;             /* 0x18 */
    u32 ip;                 /* 0x1c */
    u16 port;               /* 0x20 */
    u8 pad22[2];
    char *path;             /* 0x24 */
    s32 secure;             /* 0x28 */
    char *extraHdr;         /* 0x2c */
    u8 pad30[0x38 - 0x30];
    s32 keepAlive;          /* 0x38 */
    s32 err;                /* 0x3c */
    u8 pad40[0x4c - 0x40];
    s32 sock;               /* 0x4c */
    s32 sockErr;            /* 0x50 */
    W96Buf send;            /* 0x54 */
    W96Buf send2;           /* 0x78 */
    W96Buf hdr;             /* 0x9c */
    W96Buf recv;            /* 0xc0 */
    u8 padE4[0x120 - 0xe4];
    s32 failed;             /* 0x120 */
    u8 pad124[0x160 - 0x124];
    void *post;             /* 0x160 */
    void *postLens;         /* 0x164 */
    u8 pad168[0x170 - 0x168];
    s32 postLen;            /* 0x170 */
    u8 pad174[0x180 - 0x174];
    s32 rawPost;            /* 0x180 */
    u8 pad184[0x188 - 0x184];
    char *proxy;            /* 0x188 */
    u8 pad18C[0x194 - 0x18c];
    s32 useSend2;           /* 0x194 */
} W96HReq;

BOOL ghiAppendDataToBuffer(W96Buf *b, const char *s, s32 n);
BOOL ghiAppendHeaderToBuffer(W96Buf *b, const char *name, const char *val);
BOOL ghiAppendCharToBuffer(W96Buf *b, char ch);
BOOL ghiAppendIntToBuffer(W96Buf *b, s32 v);
BOOL ghiEncryptDataToBuffer(W96Buf *b, const char *data, s32 len);
void ghiResetBuffer(W96Buf *b);
BOOL ghiSendBufferedData(void *c);
void ghiCallProgressCallback(void *c, s32 a, s32 b);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *strstr(const char *s, const char *sub);
s32 OS_SPrintf(char *dst, const char *fmt, ...);

#ifdef __cplusplus
}
#endif
#endif

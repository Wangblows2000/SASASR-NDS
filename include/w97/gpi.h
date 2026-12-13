#ifndef W97_GPI_H
#define W97_GPI_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */
typedef struct W97Buf {
    char *buffer;   /* 0x00 */
    s32 size;       /* 0x04 */
    s32 len;        /* 0x08 */
    s32 pos;        /* 0x0c */
} W97Buf;

/* connection object: *(W97Conn **)conn */
typedef struct W97Conn {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
} W97Conn;

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *func_0209c68c(void *p, u32 size);
u32 func_0209c198(void);
void func_0209c1d4(u32 ms);
char *func_020e3a28(const char *s, const char *sub);
s32 func_020e392c(const char *a, const char *b, u32 n);
s32 func_020e49ac(const char *s);
void func_020e1294(void *dst, const void *src, u32 n);
void func_020e12ac(void *dst, const void *src, u32 n);
void func_020abe6c(W97Conn **c, s32 code, const char *msg);
void func_020abe88(W97Conn **c, const char *msg);
void func_020a5dac(W97Conn **c, s32 err, s32 fatal);
s32 func_020a57e0(void *c, W97Buf *b, const char *s);
s32 func_020a57fc(void *c, W97Buf *b, u32 v);

#ifdef __cplusplus
}
#endif
#endif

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

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *gsirealloc(void *p, u32 size);
u32 current_time(void);
void msleep(u32 ms);
char *strstr(const char *s, const char *sub);
s32 strncmp(const char *a, const char *b, u32 n);
s32 atoi(const char *s);
void memcpy(void *dst, const void *src, u32 n);
void memmove(void *dst, const void *src, u32 n);
void gpiSetError(W97Conn **c, s32 code, const char *msg);
void gpiSetErrorString(W97Conn **c, const char *msg);
void gpiCallErrorCallback(W97Conn **c, s32 err, s32 fatal);
s32 gpiAppendStringToBuffer(void *c, W97Buf *b, const char *s);
s32 gpiAppendIntToBuffer(void *c, W97Buf *b, u32 v);

#ifdef __cplusplus
}
#endif
#endif

#ifndef W34_HCONN_H
#define W34_HCONN_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W34HConn {
    u8 pad0[4];
    s32 id;                 /* 0x04 */
    u8 pad8[0x10 - 8];
    s32 state;              /* 0x10 */
    u8 pad14[4];
    char *host;             /* 0x18 */
    u32 ip;                 /* 0x1c */
    u8 pad20[0x3c - 0x20];
    s32 err;                /* 0x3c */
    u8 pad40[0x4c - 0x40];
    s32 sock;               /* 0x4c */
    u8 pad50[0x120 - 0x50];
    s32 failed;             /* 0x120 */
    u8 pad124[0x16c - 0x124];
    s32 sent;               /* 0x16c */
    u8 pad170[0x17c - 0x170];
    s32 unk17C;             /* 0x17c */
    s32 unk180;             /* 0x180 */
    u8 pad184[0x188 - 0x184];
    char *proxy;            /* 0x188 */
    u8 pad18C[0x1b0 - 0x18c];
    s32 dns;                /* 0x1b0 */
} W34HConn;

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void ghiCallProgressCallback(W34HConn *c, s32 a, s32 b);

#ifdef __cplusplus
}
#endif
#endif

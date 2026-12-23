#ifndef LIBS_GAMESPY_GHTTP_GHTTPCALLBACKS_H
#define LIBS_GAMESPY_GHTTP_GHTTPCALLBACKS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"

typedef struct GHIBuffer GHIBuffer;
typedef struct W34GConn W34GConn;

typedef s32 (*W34GConnCb)(void *req, s32 err, char *buf, s32 len, void *param);

struct W34GConn {
    u8 pad0[4];
    void *req;          /* 0x04 */
    u8 pad8[4];
    s32 unkC;           /* 0x0c */
    s32 state;          /* 0x10 */
    u8 pad14[0x3c - 0x14];
    s32 err;            /* 0x3c */
    u8 pad40[4];
    W34GConnCb cb;      /* 0x44 */
    void *param;        /* 0x48 */
    s32 sock;           /* 0x4c */
    s32 sockErr;        /* 0x50 */
    GHIBuffer send;       /* 0x54 */
    u8 pad78[0xe8 - 0x78];
    char *recvData;     /* 0xe8 */
    u8 padEC[0x100 - 0xec];
    s32 unk100;         /* 0x100 */
    u8 pad104[0x120 - 0x104];
    s32 failed;         /* 0x120 */
    s32 recvLen;        /* 0x124 */
    u8 pad128[0x16c - 0x128];
    s32 sent;           /* 0x16c */
    u8 pad170[0x17c - 0x170];
    s32 unk17C;         /* 0x17c */
    u8 pad180[0x194 - 0x180];
    s32 unk194;         /* 0x194 */
    u8 pad198[4];
    s32 unk19C;         /* 0x19c */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210f6b8[];

void ghiCallCompletedCallback(W34GConn *c);
void ghiCallProgressCallback(u8 *p0, s32 p1, s32 p2);
void ghiCallPostCallback(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPCALLBACKS_H */

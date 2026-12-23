#ifndef LIBS_GAMESPY_GHTTP_GHTTPBUFFER_H
#define LIBS_GAMESPY_GHTTP_GHTTPBUFFER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/ghttp/ghttpMain.h"

typedef struct GHIBuffer GHIBuffer;
typedef struct GHIConnection GHIConnection;
typedef struct UnkCtx_0209ec58 UnkCtx_0209ec58;
typedef struct UnkObj_0209ec58 UnkObj_0209ec58;

struct GHIBuffer {
    /* 000 */ GHIConnection *connection;  /* gets completed/result on errors */
    /* 004 */ char *data;
    /* 008 */ s32 size;  /* allocated bytes */
    /* 00c */ s32 len;  /* 0x0c bytes stored */
    /* 010 */ s32 pos;  /* read or send position */
    /* 014 */ s32 sizeIncrement;  /* growth step of ghiResizeBuffer */
    /* 018 */ GHTTPBool fixed;  /* may not grow */
    /* 01c */ GHTTPBool dontFree;  /* data belongs to the caller */
    /* 020 */ GHTTPBool readOnly;  /* append is refused, reset writes no terminator */
};

typedef s32 (*UnkCb_0209ec58)(struct UnkCtx_0209ec58 *ctx, void *sub, const char *src, s32 len, u8 *dst, s32 *avail);

struct UnkCtx_0209ec58 {
    u8 pad0[0x190];
    u8 sub[4];              /* 0x190 */
    void *unk194;           /* 0x194 */
    u8 pad198[4];
    void *unk19C;           /* 0x19c */
    u8 pad1A0[0x1a8 - 0x1a0];
    UnkCb_0209ec58 cb1A8;   /* 0x1a8 */
};

struct UnkObj_0209ec58 {
    UnkCtx_0209ec58 *ctx;   /* 0x00 */
    u8 *buf;                /* 0x04 */
    s32 size;               /* 0x08 */
    s32 used;               /* 0x0c */
    u8 pad10[4];
    s32 unk14;              /* 0x14 */
    u8 pad18[0x20 - 0x18];
    s32 unk20;              /* 0x20 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210f66c[];
extern char data_0210f6ac[];
extern char data_0210f6b0[];
extern char data_0210f6b4[];

s32 ghiResizeBuffer(u8 *p0, s32 p1);
s32 ghiInitBuffer(s32 p0, u8 *p1, s32 p2, s32 p3);
s32 ghiInitFixedBuffer(s32 p0, u8 *p1, u8 *p2, s32 p3);
s32 ghiInitReadOnlyBuffer(s32 p0, u8 *p1, s32 p2, s32 p3);
void ghiFreeBuffer(u8 *p0);
BOOL ghiAppendDataToBuffer(GHIBuffer *b, const char *s, s32 n);
BOOL ghiEncryptDataToBuffer(UnkObj_0209ec58 *o, const char *s, s32 len);
BOOL ghiAppendHeaderToBuffer(GHIBuffer *b, const char *key, const char *value);
BOOL ghiAppendCharToBuffer(GHIBuffer *b, char c);
BOOL ghiAppendIntToBuffer(GHIBuffer *b, s32 v);
void ghiResetBuffer(GHIBuffer *b);
BOOL ghiSendBufferedData(GHIConnection *c);
BOOL ghiReadDataFromBufferFixed(GHIBuffer *b, void *dst, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPBUFFER_H */

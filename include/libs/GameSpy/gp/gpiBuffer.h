#ifndef LIBS_GAMESPY_GP_GPIBUFFER_H
#define LIBS_GAMESPY_GP_GPIBUFFER_H

#include <nitro/types.h>
#include "base.h"

typedef struct GPIBuffer GPIBuffer;
typedef struct GPIMessage GPIMessage;
typedef struct GPIPeer GPIPeer;

struct GPIBuffer {
    /* 000 */ char *buffer;
    /* 004 */ s32 size;
    /* 008 */ s32 len;
    /* 00c */ s32 pos;
};

struct GPIMessage {
    /* 000 */ GPIBuffer buffer;
    /* 010 */ int type;  /* GPI_BM_ */
    /* 014 */ int start;  /* offset of the body behind the header */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02110338[];
extern char data_02110348[];
extern char data_0211034c[];
extern char data_02110374[];
extern char data_02110398[];
extern char data_021103ac[];
extern char data_021103d8[];
extern char data_021103fc[];
extern char data_02110410[];
extern char data_02110424[];
extern char data_0211042c[];
extern char data_02110430[];
extern s32 sSendRecvCount_gpiBuffer[2];

int gpiAppendCharToBuffer(void *p, GPIMessage *b, int c);
int gpiAppendStringToBufferLen(void *p, GPIMessage *b, const char *s, s32 n);
void gpiAppendStringToBuffer(s32 p0, s32 p1, s32 p2);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);
int gpiSendData(u8 **p, s32 sock, char *buf, s32 len, s32 *closed, s32 *got, const char *tag);
s32 func_020a590c(void);
int gpiSendOrBufferStringLenToPeer(u8 **p, GPIPeer *c, const char *src, s32 n);
void gpiSendOrBufferString(s32 p0, s32 p1, s32 p2);
int gpiRecvToBuffer(u8 **p, s32 sock, GPIBuffer *b, s32 *outTotal, s32 *outClosed, const char *tag);
int gpiSendFromBuffer(void *p, void *a1, GPIBuffer *b, s32 *out, BOOL shift, void *x);
int gpiSendBufferToPeer(u8 **p, u32 a1, u16 a2, GPIBuffer *b, s32 *out, BOOL compact);
int gpiReadMessageFromBuffer(void *p, GPIBuffer *b, char **body, s32 *code, s32 *size);
int gpiClipBufferToPosition(void *p, GPIBuffer *b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIBUFFER_H */

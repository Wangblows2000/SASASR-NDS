#ifndef LIBS_GAMESPY_GT2_GT2BUFFER_H
#define LIBS_GAMESPY_GT2_GT2BUFFER_H

#include <nitro/types.h>
#include "base.h"

typedef struct GTI2Buffer GTI2Buffer;

struct GTI2Buffer {
    /* 000 */ u8 *buffer;
    /* 004 */ s32 size;
    /* 008 */ s32 len;  /* used bytes */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 gti2AllocateBuffer(u8 *p0, s32 p1);
s32 gti2GetBufferFreeSpace(u8 *p0);
void gti2BufferWriteByte(u8 *p0, s32 p1);
void gti2BufferWriteUShort(u8 *p0, s32 p1);
void gti2BufferWriteData(u8 *p0, s32 p1, s32 p2);
void gti2BufferShorten(GTI2Buffer *b, s32 off, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2BUFFER_H */

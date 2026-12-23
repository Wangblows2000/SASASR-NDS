#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Buffer.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

s32 gti2AllocateBuffer(u8 *p0, s32 p1) {
    s32 t0 = ((s32 (*)())gsimalloc)(p1);
    *(u32 *)p0 = t0;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    return 1;
}

s32 gti2GetBufferFreeSpace(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x4) - *(u32 *)((u8 *)p0 + 0x8));
}

void gti2BufferWriteByte(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
    *(u8 *)((u8 *)*(u32 *)p0 + t0) = p1;
}

void gti2BufferWriteUShort(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
    *(u8 *)((u8 *)*(u32 *)p0 + t0) = ((s32)(s32)p1 >> 8);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
    *(u8 *)((u8 *)*(u32 *)p0 + t1) = p1;
}

void gti2BufferWriteData(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        if ((s32)p2 != 0) {
            s32 v0 = (s32)p2;
            if ((s32)p2 == -1) {
                s32 t1 = strlen((const char *)p1);
                v0 = t1;
            }
            memcpy((void *)(*(u32 *)p0 + *(u32 *)((u8 *)p0 + 0x8)), (const void *)p1, v0);
            *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + v0);
        }
    }
}

void gti2BufferShorten(GTI2Buffer *b, s32 off, s32 n) {
    if (off == -1) {
        off = b->len - n;
    }
    memmove(b->buffer + off, b->buffer + off + n, b->len - off - n);
    b->len -= n;
}

#pragma thumb reset


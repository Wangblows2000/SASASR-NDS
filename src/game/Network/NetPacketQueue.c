#include <nitro/types.h>
#include "game/Network/NetPacketQueue.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on
void NetPacketQueue_Init(NetPacketQueue *p, u32 a, u32 b, u32 c, u8 d)
{
    p->buffer = (u8 *)a;
    p->size = b;
    p->overflowSize = c;
    p->canOverwrite = d;
    p->used = 0;
    p->writePos = 0;
    p->readPos = 0;
}

BOOL NetPacketQueue_Push(NetPacketQueue *rb, u8 *src) {
    u32 hdr;
    u32 len;
    u32 alen;
    u32 n;
    MI_CpuCopy8(src, &hdr, 4);
    len = hdr >> 16;
    alen = len + 3;
    alen &= ~3;
    if (rb->used + alen > rb->size) {
        if (!rb->canOverwrite) {
            return FALSE;
        }
        while (rb->used + alen > rb->size) {
            u32 sz = ((*(u32 *)(rb->buffer + rb->readPos) >> 16) + 3) & ~3;
            u32 e;
            rb->readPos += sz;
            if (rb->readPos >= rb->size) {
                rb->readPos -= rb->size;
            }
            e = OS_DisableInterrupts();
            rb->used -= sz;
            OS_RestoreInterrupts(e);
        }
    }
    n = len;
    if (rb->writePos + n > rb->size) {
        n = rb->size - rb->writePos;
    }
    MI_CpuCopy8(src, rb->buffer + rb->writePos, n);
    rb->writePos += n;
    if (rb->writePos == rb->size) {
        rb->writePos = 0;
    }
    if (n != len) {
        u32 rem = len - n;
        if (rb->overflowSize >= rem) {
            MI_CpuCopy8(src + n, rb->buffer + rb->size, rem);
        }
        MI_CpuCopy8(src + n, rb->buffer + rb->writePos, rem);
        rb->writePos += rem;
    }
    rb->writePos += alen - len;
    {
        u32 e = OS_DisableInterrupts();
        rb->used += alen;
        OS_RestoreInterrupts(e);
    }
    return TRUE;
}

s32 NetPacketQueue_Peek(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x10) == 0) {
        return 0;
    }
    return (*(u32 *)((u8 *)p0 + 0x14) + *(u32 *)((u8 *)p0 + 0xc));
}

void NetPacketQueue_Pop(NetPacketQueue *r) {
    u32 len = ((*(u32 *)(r->buffer + r->readPos) >> 16) + 3) & ~3;
    u32 e;
    r->readPos += len;
    if (r->readPos >= r->size) {
        r->readPos -= r->size;
    }
    e = OS_DisableInterrupts();
    r->used -= len;
    OS_RestoreInterrupts(e);
}

void NetPacketQueue_Clear(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

#pragma thumb reset


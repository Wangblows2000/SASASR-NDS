#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 size;
    u32 f4;
    u32 wpos;
    u32 rpos;
    u32 used;
    u8 *buf;
    u8 overwrite;
} UnkStruct_0204130c;

void MI_CpuCopy8(const void *src, void *dst, u32 n);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

BOOL NetPacketQueue_Push(UnkStruct_0204130c *rb, u8 *src) {
    u32 hdr;
    u32 len;
    u32 alen;
    u32 n;
    MI_CpuCopy8(src, &hdr, 4);
    len = hdr >> 16;
    alen = len + 3;
    alen &= ~3;
    if (rb->used + alen > rb->size) {
        if (!rb->overwrite) {
            return FALSE;
        }
        while (rb->used + alen > rb->size) {
            u32 sz = ((*(u32 *)(rb->buf + rb->rpos) >> 16) + 3) & ~3;
            u32 e;
            rb->rpos += sz;
            if (rb->rpos >= rb->size) {
                rb->rpos -= rb->size;
            }
            e = OS_DisableInterrupts();
            rb->used -= sz;
            OS_RestoreInterrupts(e);
        }
    }
    n = len;
    if (rb->wpos + n > rb->size) {
        n = rb->size - rb->wpos;
    }
    MI_CpuCopy8(src, rb->buf + rb->wpos, n);
    rb->wpos += n;
    if (rb->wpos == rb->size) {
        rb->wpos = 0;
    }
    if (n != len) {
        u32 rem = len - n;
        if (rb->f4 >= rem) {
            MI_CpuCopy8(src + n, rb->buf + rb->size, rem);
        }
        MI_CpuCopy8(src + n, rb->buf + rb->wpos, rem);
        rb->wpos += rem;
    }
    rb->wpos += alen - len;
    {
        u32 e = OS_DisableInterrupts();
        rb->used += alen;
        OS_RestoreInterrupts(e);
    }
    return TRUE;
}

#pragma thumb reset

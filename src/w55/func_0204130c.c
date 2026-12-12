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

void func_020d5208(const void *src, void *dst, u32 n);
u32 func_020d83fc(void);
void func_020d8410(u32 e);

BOOL func_0204130c(UnkStruct_0204130c *rb, u8 *src) {
    u32 hdr;
    u32 len;
    u32 alen;
    u32 n;
    func_020d5208(src, &hdr, 4);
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
            e = func_020d83fc();
            rb->used -= sz;
            func_020d8410(e);
        }
    }
    n = len;
    if (rb->wpos + n > rb->size) {
        n = rb->size - rb->wpos;
    }
    func_020d5208(src, rb->buf + rb->wpos, n);
    rb->wpos += n;
    if (rb->wpos == rb->size) {
        rb->wpos = 0;
    }
    if (n != len) {
        u32 rem = len - n;
        if (rb->f4 >= rem) {
            func_020d5208(src + n, rb->buf + rb->size, rem);
        }
        func_020d5208(src + n, rb->buf + rb->wpos, rem);
        rb->wpos += rem;
    }
    rb->wpos += alen - len;
    {
        u32 e = func_020d83fc();
        rb->used += alen;
        func_020d8410(e);
    }
    return TRUE;
}

#pragma thumb reset

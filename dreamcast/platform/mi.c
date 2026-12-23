/* Memory copy and fill functions (MI_*, MIi_*) and the DMA calls that only move memory.
 * All copies run from low to high addresses, as the original loops did: some callers copy
 * overlapping blocks downwards, which memcpy does not promise. The LZ decoders and the page
 * cache are the original C files. */
#include <nitro/types.h>

#define PREFETCH(p) __builtin_prefetch(p)

static inline void copy_words(u32 *d, const u32 *s, u32 n)
{
    while (n >= 8) {
        u32 a = s[0], b = s[1], c = s[2], e = s[3];
        PREFETCH(s + 16);
        d[0] = a; d[1] = b; d[2] = c; d[3] = e;
        a = s[4]; b = s[5]; c = s[6]; e = s[7];
        d[4] = a; d[5] = b; d[6] = c; d[7] = e;
        s += 8;
        d += 8;
        n -= 8;
    }
    while (n != 0) {
        *d++ = *s++;
        n--;
    }
}

static inline void fill_words(u32 *d, u32 v, u32 n)
{
    while (n >= 8) {
        d[0] = v; d[1] = v; d[2] = v; d[3] = v;
        d[4] = v; d[5] = v; d[6] = v; d[7] = v;
        d += 8;
        n -= 8;
    }
    while (n != 0) {
        *d++ = v;
        n--;
    }
}

/* Element counts: the original loops ran while the offset was below size (signed). */
static inline u32 count_of(s32 size, u32 unit)
{
    return size > 0 ? ((u32)size + unit - 1) / unit : 0;
}

void MIi_CpuClear32(u32 v, void *dst, s32 size)
{
    fill_words(dst, v, count_of(size, 4));
}

void MIi_CpuCopy32(const void *src, void *dst, s32 size)
{
    copy_words(dst, src, count_of(size, 4));
}

void MIi_CpuClearFast(u32 v, void *dst, u32 size)
{
    MIi_CpuClear32(v, dst, (s32)size);
}

void MIi_CpuCopyFast(const void *src, void *dst, u32 size)
{
    MIi_CpuCopy32(src, dst, (s32)size);
}

void MIi_CpuClear16(u16 v, void *dst, s32 size)
{
    u16 *d = dst;
    u32 n = count_of(size, 2);
    if (n != 0 && ((u32)d & 2)) {
        *d++ = v;
        n--;
    }
    fill_words((u32 *)d, v | (u32)v << 16, n >> 1);
    if (n & 1) {
        d[n - 1] = v;
    }
}

void MIi_CpuCopy16(const void *src, void *dst, s32 size)
{
    const u16 *s = src;
    u16 *d = dst;
    u32 n = count_of(size, 2);
    /* word copies only when they cannot change the result of an overlapping copy */
    if ((((u32)s ^ (u32)d) & 2) == 0 && (u32)((const u8 *)d - (const u8 *)s) >= 32) {
        if (n != 0 && ((u32)d & 2)) {
            *d++ = *s++;
            n--;
        }
        copy_words((u32 *)d, (const u32 *)s, n >> 1);
        d += n & ~1u;
        s += n & ~1u;
        n &= 1;
    }
    while (n != 0) {
        *d++ = *s++;
        n--;
    }
}

/* The destination is one fixed word. */
void MIi_CpuSend32(const void *src, volatile void *dst, s32 size)
{
    const u32 *s = src;
    u32 n = count_of(size, 4);
    while (n != 0) {
        *(vu32 *)dst = *s++;
        n--;
    }
}

void MI_Copy32B(const void *src, void *dst)
{
    copy_words(dst, src, 8);
}

void MI_Copy36B(const void *src, void *dst)
{
    copy_words(dst, src, 9);
}

void MI_CpuFill8(void *dst, u8 data, u32 size)
{
    u8 *d = dst;
    while (size != 0 && ((u32)d & 3)) {
        *d++ = data;
        size--;
    }
    fill_words((u32 *)d, data * 0x01010101u, size >> 2);
    d += size & ~3u;
    for (size &= 3; size != 0; size--) {
        *d++ = data;
    }
}

void MI_CpuCopy8(const void *src, void *dst, u32 size)
{
    const u8 *s = src;
    u8 *d = dst;
    if ((((u32)s ^ (u32)d) & 3) == 0 && (u32)(d - s) >= 32) {
        while (size != 0 && ((u32)d & 3)) {
            *d++ = *s++;
            size--;
        }
        copy_words((u32 *)d, (const u32 *)s, size >> 2);
        d += size & ~3u;
        s += size & ~3u;
        size &= 3;
    }
    while (size != 0) {
        *d++ = *s++;
        size--;
    }
}

void MI_CpuCopy(const void *src, void *dst, u32 size)
{
    MI_CpuCopy8(src, dst, size);
}

/* overlapping blocks in either direction */
void MI_CpuMove(const void *src, void *dst, u32 size)
{
    const u8 *s = src;
    u8 *d = dst;
    if (d <= s || d >= s + size) {
        MI_CpuCopy8(src, dst, size);
        return;
    }
    s += size;
    d += size;
    while (size != 0) {
        *--d = *--s;
        size--;
    }
}

s32 MI_CpuCompare(const void *a, const void *b, u32 size)
{
    const u8 *p = a;
    const u8 *q = b;
    for (; size != 0; size--, p++, q++) {
        if (*p != *q) {
            return *p - *q;
        }
    }
    return 0;
}

/* --- DMA: finished when the call returns ------------------------------------------------------- */

typedef void (*DmaCallback)(void *arg);

void MIi_DmaFill32(u32 ch, u32 dst, u32 value, u32 size, BOOL wait)
{
    fill_words((u32 *)dst, value, size >> 2);
}

void MIi_DmaCopy32(u32 ch, u32 src, u32 dst, u32 size, BOOL wait)
{
    copy_words((u32 *)dst, (const u32 *)src, size >> 2);
}

void MIi_DmaCopy16(u32 ch, u32 src, u32 dst, u32 size, BOOL wait)
{
    MIi_CpuCopy16((const void *)src, (void *)dst, (s32)(size & ~1u));
}

void MIi_DmaFill32Async(u32 ch, u32 dst, u32 value, u32 size, DmaCallback cb, void *arg, BOOL flag)
{
    fill_words((u32 *)dst, value, size >> 2);
    if (cb != NULL) {
        cb(arg);
    }
}

void MIi_DmaCopy32Async(u32 ch, u32 src, u32 dst, u32 size, DmaCallback cb, void *arg, BOOL flag)
{
    copy_words((u32 *)dst, (const u32 *)src, size >> 2);
    if (cb != NULL) {
        cb(arg);
    }
}

void MI_WaitDma(u32 ch)
{
}

void MI_StopDma(u32 ch)
{
}

void MI_StopAllDma(void)
{
}

void MI_Init(void)
{
}

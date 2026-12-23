#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_memory.h"

void MIi_CpuClear16(u16 v, void *dst, s32 size) {
    s32 i;
    for (i = 0; i < size; i += 2) {
        *(u16 *)((u8 *)dst + i) = v;
    }
}

void MIi_CpuCopy16(const void *src, void *dst, s32 size) {
    s32 i;
    for (i = 0; i < size; i += 2) {
        *(u16 *)((u8 *)dst + i) = *(const u16 *)((const u8 *)src + i);
    }
}

void MIi_CpuClear32(u32 v, void *dst, s32 size) {
    s32 i;
    for (i = 0; i < size; i += 4) {
        *(u32 *)((u8 *)dst + i) = v;
    }
}

void MIi_CpuCopy32(const void *src, void *dst, s32 size) {
    s32 i;
    for (i = 0; i < size; i += 4) {
        *(u32 *)((u8 *)dst + i) = *(const u32 *)((const u8 *)src + i);
    }
}

/* the destination is a fixed port */
void MIi_CpuSend32(const void *src, volatile void *dst, s32 size) {
    s32 i;
    for (i = 0; i < size; i += 4) {
        *(vu32 *)dst = *(const u32 *)((const u8 *)src + i);
    }
}

void MIi_CpuClearFast(u32 data, void *dest, u32 size) {
    MIi_CpuClear32(data, dest, size);
}

void MIi_CpuCopyFast(const void *src, void *dest, u32 size) {
    MIi_CpuCopy32(src, dest, size);
}

void MI_Copy32B(const void *src, void *dst) {
    MIi_CpuCopy32(src, dst, 32);
}

void MI_Copy36B(const void *src, void *dst) {
    MIi_CpuCopy32(src, dst, 36);
}

void MI_CpuFill8(void *dest, u8 data, u32 size) {
    u8 *d = dest;
    u32 v = data * 0x01010101;
    while (size != 0 && ((u32)d & 3)) {
        *d++ = data;
        size--;
    }
    while (size >= 4) {
        *(u32 *)d = v;
        d += 4;
        size -= 4;
    }
    while (size != 0) {
        *d++ = data;
        size--;
    }
}

void MI_CpuCopy8(const void *src, void *dst, u32 size) {
    const u8 *s = src;
    u8 *d = dst;
    if ((((u32)s ^ (u32)d) & 3) == 0) {
        while (size != 0 && ((u32)d & 3)) {
            *d++ = *s++;
            size--;
        }
        while (size >= 4) {
            *(u32 *)d = *(const u32 *)s;
            s += 4;
            d += 4;
            size -= 4;
        }
    }
    while (size != 0) {
        *d++ = *s++;
        size--;
    }
}


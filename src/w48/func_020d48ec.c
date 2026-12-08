#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 pad0;
    u8 *recv;
    u32 size;
    s32 max;
} UnkStruct_02129668;
extern UnkStruct_02129668 data_02129668;

BOOL func_020d49fc(u16 aid);
u8 *func_020d4998(u8 *dst, u16 aid);
void func_020d5208(const void *src, void *dst, u32 len);

u8 *func_020d48ec(u8 *src, u8 *dst, u16 aid) {
    u8 *r;
    switch (dst[0] = src[0]) {
    case 7:
        if (func_020d49fc(aid)) {
            return data_02129668.recv + (aid - 1) * 32;
        }
        dst[2] = src[1];
        if (dst[2] > data_02129668.max) {
            return NULL;
        }
        func_020d5208(src + 2, dst + 3, data_02129668.size);
        r = func_020d4998(dst, aid);
        break;
    case 8:
        r = src + 3;
        *(u16 *)(dst + 2) = src[1];
        *(u16 *)(dst + 2) = *(volatile u16 *)(dst + 2) | (u16)((src[2] << 8) & 0xff00);
        break;
    case 9:
        r = src + 3;
        *(u16 *)(dst + 2) = src[1];
        *(u16 *)(dst + 2) = *(volatile u16 *)(dst + 2) | (u16)((src[2] << 8) & 0xff00);
        func_020d5208(r, dst + 4, data_02129668.size);
        r += data_02129668.size;
        break;
    default:
        return NULL;
    }
    return r;
}

#pragma thumb reset

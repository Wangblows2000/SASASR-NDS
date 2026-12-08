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
void func_020d5208(const void *src, void *dst, u32 len);

u8 *func_020d4998(u8 *dst, u16 aid) {
    u32 off;
    u8 n;
    if (data_02129668.recv == NULL) {
        return NULL;
    }
    n = dst[2];
    if (n > data_02129668.max) {
        return NULL;
    }
    off = (aid - 1) * 32;
    func_020d5208(dst + 3, data_02129668.recv + off + n * data_02129668.size, data_02129668.size);
    *(u32 *)(data_02129668.recv + 0x1e0 + (aid - 1) * 4) |= 1 << n;
    if (func_020d49fc(aid)) {
        return data_02129668.recv + off;
    }
    return NULL;
}

#pragma thumb reset

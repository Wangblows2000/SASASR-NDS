#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

typedef void *(*W60Alloc_02071654)(s32 heap, u32 size);
typedef void (*W60Free_02071654)(s32 heap, void *p, u32 size);

extern u8 data_0211bf90[];
s32 func_02072b2c(u32 a, s32 b);
BOOL func_02071758(void);
s32 func_02074b48(u8 *a, u32 buf);
void func_02074b80(u8 *a);
void func_02074b18(u32 buf);

s32 func_02071654(void) {
    W60Alloc_02071654 alloc = *(W60Alloc_02071654 *)(W24_CTX + 0x120c);
    W60Free_02071654 free = *(W60Free_02071654 *)(W24_CTX + 0x1210);
    s32 st;
    void *p;

    if (func_02072b2c(W24_U32(W24_CTX, 0x1314), 0) != 1) {
        W24_S32(W24_CTX, 0x1008) = 0x4e84;
        return 0xe;
    }
    if (func_02071758()) {
        return 0xe;
    }
    st = W24_S32(W24_CTX, 0x1008);
    if (st < 0x4e84) {
        if (st == 0x4e22) {
            p = alloc(0, 0x71f);
            if (p == NULL) {
                W24_S32(W24_CTX, 0x1008) = 0x4e84;
                return 2;
            }
            if (func_02074b48(data_0211bf90, ((u32)p + 0x1f) & ~0x1f) != 1) {
                free(0, p, 0);
                W24_S32(W24_CTX, 0x1008) = 0x4e84;
                return 0xf;
            }
            free(0, p, 0);
        }
        return 0x15;
    }
    switch (st) {
    case 0x4e88:
        func_02074b80(data_0211bf90);
        W24_S32(W24_CTX, 0x1008) = 0x4e88;
        return 0x10;
    case 0x4e8c:
        p = alloc(0, 0x700);
        if (p == NULL) {
            W24_S32(W24_CTX, 0x1008) = 0x4e8c;
            return 0x11;
        }
        func_02074b18(((u32)p + 0x1f) & ~0x1f);
        free(0, p, 0);
        W24_S32(W24_CTX, 0x1008) = 0x4e8c;
        return 0x11;
    }
    return 0x12;
}

#pragma thumb reset

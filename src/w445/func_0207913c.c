// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    void *(*alloc)(u32 size);
    u8 pad8[0x40 - 8];
    u32 x40;
    u8 pad44[0x54 - 0x44];
    void *x54;
    u8 pad58[4];
    u32 x5c;
    u8 pad60[0x70 - 0x60];
    u32 x70;
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 data_0211ecf0;

void func_020790a0(void);
s32 func_02078f80(void (*cb)(void), u32 buf, u32 size);
void func_02079100(void);
void func_020d6ec8(u32 ms);
s32 func_020790c8(void);

/* 64-bit arithmetic keeps the mask in a register instead of a bics. */
static inline u32 RoundUp32(s32 x) {
    return ((u64)x + 31) & ~31ULL;
}

s32 func_0207913c(u32 idx) {
    s32 run = 1;
    s32 ret;
    u32 base;
    s32 msg;
    u32 sz;
    u32 size;

    data_0211ecf0.x70 = idx;
    func_020790a0();
    sz = idx * 0xd0;
    data_0211ecf0.x54 = data_0211ecf0.alloc(sz + 0x24d0 + idx * 0xc0);
    if (data_0211ecf0.x54 == NULL) {
        return -1;
    }
    base = RoundUp32((u32)data_0211ecf0.x54);
    data_0211ecf0.x40 = base;
    size = sz + 0x2490;
    data_0211ecf0.x5c = RoundUp32(base + size);
    if (func_02078f80(func_02079100, base, size) == 0) {
        return -2;
    }
    do {
        func_020d6ec8(10);
        while ((msg = func_020790c8()) != 0) {
            switch (msg) {
            case 4:
            case 5:
                break;
            case 6:
                run = 0;
                ret = 1;
                break;
            default:
                run = 0;
                ret = -2;
                break;
            }
        }
    } while (run != 0);
    return ret;
}

#pragma thumb reset

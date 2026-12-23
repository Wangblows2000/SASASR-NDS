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

extern UnkStruct_0211ecf0 sRakuRaku;

void RakuRaku_ClearMessages(void);
s32 RakuRaku_WcmStartup(void (*cb)(void), u32 buf, u32 size);
void RakuRaku_PushMessage(void);
void OS_Sleep(u32 ms);
s32 RakuRaku_PopMessage(void);

/* 64-bit arithmetic keeps the mask in a register instead of a bics. */
static inline u32 RoundUp32(s32 x) {
    return ((u64)x + 31) & ~31ULL;
}

s32 RakuRaku_StartWireless(u32 idx) {
    s32 run = 1;
    s32 ret;
    u32 base;
    s32 msg;
    u32 sz;
    u32 size;

    sRakuRaku.x70 = idx;
    RakuRaku_ClearMessages();
    sz = idx * 0xd0;
    sRakuRaku.x54 = sRakuRaku.alloc(sz + 0x24d0 + idx * 0xc0);
    if (sRakuRaku.x54 == NULL) {
        return -1;
    }
    base = RoundUp32((u32)sRakuRaku.x54);
    sRakuRaku.x40 = base;
    size = sz + 0x2490;
    sRakuRaku.x5c = RoundUp32(base + size);
    if (RakuRaku_WcmStartup(RakuRaku_PushMessage, base, size) == 0) {
        return -2;
    }
    do {
        OS_Sleep(10);
        while ((msg = RakuRaku_PopMessage()) != 0) {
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

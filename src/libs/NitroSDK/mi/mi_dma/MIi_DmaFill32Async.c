#include <nitro/types.h>

#pragma thumb on

typedef void (*DmaCb_w48)(void *arg);

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void MI_WaitDma(u32 ch);
void OSi_EnterDmaCallback(u32 ch, DmaCb_w48 cb, void *arg);

void MIi_DmaFill32Async(u32 ch, u32 dest, u32 src, u32 size, DmaCb_w48 cb, void *arg, BOOL flag) {
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    MI_WaitDma(ch);
    if (cb) {
        OSi_EnterDmaCallback(ch, cb, arg);
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0xc5000000 | (size >> 2), 0x10);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x45000000 | (size >> 2), 0x14);
        }
    } else {
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0x85000000 | (size >> 2), 0x10);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x05000000 | (size >> 2), 0x14);
        }
    }
}

#pragma thumb reset

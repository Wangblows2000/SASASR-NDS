#include <nitro/types.h>

#pragma thumb on

typedef void (*DmaCb_w48)(void *arg);

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void MI_WaitDma(u32 ch);
void MIi_CheckDma0SourceAddress(u32 ch, u32 src, u32 size, u32 mode);
void OSi_EnterDmaCallback(u32 ch, DmaCb_w48 cb, void *arg);

void MIi_DmaCopy32Async(u32 ch, u32 src, u32 dest, u32 size, DmaCb_w48 cb, void *arg, BOOL flag) {
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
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
            MIi_DmaSetParameters(ch, src, dest, 0xc4000000 | (size >> 2), 0);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x44000000 | (size >> 2), 4);
        }
    } else {
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0x84000000 | (size >> 2), 0);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x04000000 | (size >> 2), 4);
        }
    }
}

#pragma thumb reset

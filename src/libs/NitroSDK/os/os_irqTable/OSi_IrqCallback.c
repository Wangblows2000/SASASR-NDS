#include <nitro/types.h>

#pragma thumb on

void OS_DisableIrqMask(u32 mask);

typedef void (*DmaIrqCb_w48)(void *arg);

extern u16 OSi_IrqCallbackInfoIndex[];
extern DmaIrqCb_w48 OSi_IrqCallbackInfo[];
extern u32 data_021296a4[];
extern void *data_021296a8[];
extern u32 OS_IRQTable[];

void OSi_IrqCallback(u32 ch) {
    u32 bit = 1 << OSi_IrqCallbackInfoIndex[ch];
    u32 off = ch * 12;
    DmaIrqCb_w48 cb = *(DmaIrqCb_w48 *)((u8 *)OSi_IrqCallbackInfo + off);
    *(DmaIrqCb_w48 *)((u8 *)OSi_IrqCallbackInfo + off) = NULL;
    if (cb) {
        cb(*(void **)((u8 *)data_021296a8 + off));
    }
    *(vu32 *)((u32)OS_IRQTable + 0x3ff8) |= bit;
    if (*(u32 *)((u8 *)data_021296a4 + off) == 0) {
        OS_DisableIrqMask(bit);
    }
}

#pragma thumb reset

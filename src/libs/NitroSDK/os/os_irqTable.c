#include <nitro/types.h>
#include "libs/NitroSDK/os/os_irqTable.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/os/os_interrupt.h"

#pragma thumb on

void OS_IrqDummy(void) {
}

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

void OSi_IrqDma0(void) {
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}

void OSi_IrqDma2(void) {
    OSi_IrqCallback(2);
}

void OSi_IrqDma3(void) {
    OSi_IrqCallback(3);
}

void OSi_IrqTimer0(void) {
    OSi_IrqCallback(4);
}

void OSi_IrqTimer1(void) {
    OSi_IrqCallback(5);
}

void OSi_IrqTimer2(void) {
    OSi_IrqCallback(6);
}

void OSi_IrqTimer3(void) {
    OSi_IrqCallback(7);
}

#pragma thumb reset


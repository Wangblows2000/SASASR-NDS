#include <nitro/types.h>

#pragma thumb on

void func_020d64c0(u32 mask);

typedef void (*DmaIrqCb_w48)(void *arg);

extern u16 data_02113c84[];
extern DmaIrqCb_w48 data_021296a0[];
extern u32 data_021296a4[];
extern void *data_021296a8[];
extern u32 data_027e0000[];

void func_020d6298(u32 ch) {
    u32 bit = 1 << data_02113c84[ch];
    u32 off = ch * 12;
    DmaIrqCb_w48 cb = *(DmaIrqCb_w48 *)((u8 *)data_021296a0 + off);
    *(DmaIrqCb_w48 *)((u8 *)data_021296a0 + off) = NULL;
    if (cb) {
        cb(*(void **)((u8 *)data_021296a8 + off));
    }
    *(vu32 *)((u32)data_027e0000 + 0x3ff8) |= bit;
    if (*(u32 *)((u8 *)data_021296a4 + off) == 0) {
        func_020d64c0(bit);
    }
}

#pragma thumb reset

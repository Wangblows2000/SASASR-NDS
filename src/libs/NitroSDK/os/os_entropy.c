#include <nitro/types.h>
#include "libs/NitroSDK/os/os_entropy.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct SysWork_020d8650 SysWork_020d8650;

struct SysWork_020d8650 {
    u8 pad0[0x3c];
    u32 vblank;          /* 0x3c */
    u8 pad40[0x40];
    u8 nvram[0x168];     /* 0x80 */
    u32 f1e8;            /* 0x1e8 */
    u32 f1ec;            /* 0x1ec */
    u8 pad1f0[0x390 - 0x1f0];
    u32 f390;            /* 0x390 */
    u16 f394;            /* 0x394 */
    u16 pad396;
    u16 f398;            /* 0x398 */
    u8 pad39a[0x3aa - 0x39a];
    u16 f3aa;            /* 0x3aa */
    u16 f3ac;            /* 0x3ac */
};

#pragma thumb on

void OS_GetLowEntropyData(u32 *seed) {
    u16 vcount;
    const SysWork_020d8650 *work;
    const u8 *mac;
    vcount = *(volatile u16 *)0x04000006;
    work = (const SysWork_020d8650 *)0x02fffc00;
    mac = (const u8 *)((u32)work->nvram + 0x74);
    seed[0] = ((u32 (*)(void))OS_GetTickLo)() | (vcount << 16);
    seed[1] = (*(u16 *)(mac + 4) << 16) ^ (u32)OSi_TickCounter;
    seed[2] = (u32)(OSi_TickCounter >> 32) ^ *(u32 *)mac ^ work->vblank;
    seed[2] = *(volatile u32 *)0x04000600 ^ seed[2];
    seed[3] = work->f1e8;
    seed[4] = work->f1ec;
    seed[5] = (work->f394 << 16) ^ work->f390;
    seed[6] = (work->f3aa << 16) | work->f3ac;
    seed[7] = (work->f398 << 16) | (*(volatile u16 *)0x04000130 | *(u16 *)0x02ffffa8);
}

#pragma thumb reset

#include <nitro/types.h>
#include "libs/NitroWiFi/CPS/network.h"

#define W41_SWAP16(x) ((u16)(((x) >> 8) | ((x) << 8)))
#define W41_IPADDR(p, off) (((u32)W41_SWAP16(*(u16 *)((u8 *)(p) + (off))) << 16) | W41_SWAP16(*(u16 *)((u8 *)(p) + (off) + 2)))

#pragma thumb on

u32 get_seqno(void) {
    wfailed.seed = data_02121e58.mul * wfailed.seed + data_02121e58.add;
    return (u32)(wfailed.seed >> 32);
}

void CPS_SocRegister(s32 p0) {
    *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4) = p0;
}

void CPS_SocUnRegister(void) {
    *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4) = 0;
}

void CPS_SocDatagramMode(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u8 *)((u8 *)t0 + 0x8) = 0xa;
        *(u32 *)((u8 *)t0 + 0x50) = 0;
    }
}

#pragma thumb reset


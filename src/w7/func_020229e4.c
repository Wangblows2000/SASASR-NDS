#include <nitro/types.h>
#pragma thumb on
extern u8 data_021056f0[];
extern u8 data_02105434[];
void func_0200d278(void *);
void func_0200d284(void *);
void func_020ea508(void *, s32, s32, void (*)(void *), void (*)(void *));
u8 *func_020229e4(u8 *p0) {
    *(u32 *)p0 = (u32)data_021056f0;
    *(u32 *)(p0 + 0x8) = 0;
    *(u32 *)(p0 + 0x208) = 0;
    *(u8 *)(p0 + 0x210) = 0;
    *(u32 *)(p0 + 0x20c) = 0;
    *(u8 *)(p0 + 0x211) = 0;
    *(u8 *)(p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)data_02105434;
    func_020ea508(p0 + 0x220, 3, 0x14, func_0200d278, func_0200d284);
    return p0;
}
#pragma thumb reset

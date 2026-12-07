#include <nitro/types.h>
#pragma thumb on
extern u8 data_021060f4[];
void func_02018784(void *);
void func_0200d278(void *);
u8 *func_02024ab0(u8 *p) {
    func_02018784(p);
    *(u32 *)p = (u32)data_021060f4;
    *(s32 *)(p + 0x668) = 0;
    *(s32 *)(p + 0x670) = 0x7d0000;
    *(s32 *)(p + 0x674) = 0;
    *(s32 *)(p + 0x678) = 2;
    *(s32 *)(p + 0x67c) = 0;
    *(s32 *)(p + 0x684) = 0x7d0000;
    *(s32 *)(p + 0x688) = 0;
    *(s32 *)(p + 0x68c) = 2;
    *(s32 *)(p + 0x694) = 0x7d0000;
    *(s32 *)(p + 0x698) = 0;
    *(s32 *)(p + 0x74c) = -1;
    *(s32 *)(p + 0x750) = -1;
    *(s32 *)(p + 0x754) = -1;
    *(s32 *)(p + 0x758) = -1;
    *(s32 *)(p + 0x75c) = -1;
    func_0200d278(p + 0x7e8);
    return p;
}
#pragma thumb reset

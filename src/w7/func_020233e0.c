#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0064;
void func_020211dc(void *);
void func_02007e44(void *, s32);
void func_02031f70(void *, u32, s32);
void func_020233e0(u8 *p) {
    data_027e0064[0xbcb] = 1;
    *(u32 *)(p + 0x214) = 0;
    *(u32 *)(p + 0x218) = 0;
    *(u32 *)(p + 0x21c) = 0;
    func_020211dc(p);
    p[0x211] = 0;
    func_02031f70(data_027e006c, *(u32 *)(data_027e0064 + 0xb20), 1);
    func_02007e44(*(void **)(data_027e006c + 0x4c), 11);
}
#pragma thumb reset

#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0064;
void func_020211dc(void *);
void func_02007e44(void *, s32);
void func_02031f70(void *, u32, s32);
void func_020208e0(u32, s32, s32, s32);
typedef struct { u8 pad[8]; u32 f8; } UnkStruct_020227ec;
void func_020227ec(UnkStruct_020227ec *p) {
    func_020211dc(p);
    func_02007e44(*(void **)(data_027e006c + 0x4c), 8);
    func_02031f70(data_027e006c, *(u32 *)(data_027e0064 + 0xb20), 1);
    func_020208e0(p->f8 + 0x7b4, 6, *(s32 *)(data_027e0064 + 0xbc0), 0);
    func_020208e0(p->f8 + 0x7b4, 10, 10, 0);
    data_027e0064[0xbcc] = 1;
}
#pragma thumb reset

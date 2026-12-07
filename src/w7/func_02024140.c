#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0064;
s32 func_02031f28(void *);
void func_0202b428(u8 *, s32, s32);
void func_0205e118(u32, s32, s32);
void func_02031f70(void *, u32, s32);
typedef struct { u8 pad[8]; u8 *f8; u32 fc; } UnkStruct_02024140;
void func_02024140(UnkStruct_02024140 *p) {
    s32 r = func_02031f28(data_027e006c);
    if (*(s32 *)(p->f8 + 0xb58) >= r) {
        if (*(u32 *)(p->f8 + 0xaa8) - p->fc >= *(s32 *)(data_027e0064 + 0xb20) / 2) {
            func_0202b428(p->f8, 1, 0);
            p->f8[0x810] = 0;
            p->f8[0xace] = 1;
            p->f8[0x7e8] = 0;
            func_0205e118(0xc1489c3f, 0, 0);
            return;
        }
    }
    func_02031f70(data_027e006c, *(u32 *)(data_027e0064 + 0xb20), 1);
}
#pragma thumb reset

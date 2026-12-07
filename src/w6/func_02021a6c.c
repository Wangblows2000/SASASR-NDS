#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStruct_02021a6c;

extern u8 *data_027e006c;
extern u8 *data_027e0064;
s32 func_02031f28(void *);
u8 *func_020214dc(UnkStruct_02021a6c *, s32);
void func_0202b428(u8 *, s32, s32);
void func_0205e118(u32, s32, s32);
void func_0205e214(u32, s32 *);
void func_02007654(void *, u32, u32, s32);
void func_02031f70(void *, u32, s32);

void func_02021a6c(UnkStruct_02021a6c *p) {
    s32 n = func_02031f28(data_027e006c);
    u8 *obj = func_020214dc(p, n);
    func_0202b428(obj, 1, 0);
    obj[0x810] = 0;
    if (obj != p->f8) {
        obj[0xace] = 1;
        obj[0x7e8] = 0;
    }
    if (obj == p->f8) {
        func_0205e118(0xc1489c3f, 0, 0);
    } else {
        s32 tmp = 0x1000;
        func_0205e214(0x919ec5a3, &tmp);
        func_0205e118(0x919ec5a3, 0, 0);
        if (n > 2) {
            func_02007654(*(void **)(data_027e006c + 0x4c), 0xe35153f9, *(u32 *)(obj + 0x83c), 60);
        }
    }
    if (p->f8[0xacc] == 0) {
        func_02031f70(data_027e006c, *(u32 *)(data_027e0064 + 0xb20), 1);
    }
}

#pragma thumb reset

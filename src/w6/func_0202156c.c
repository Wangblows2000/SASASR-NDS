#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x206];
    u8 f212;
} UnkStruct_0202156c;

extern u8 *data_027e0064;
extern void *data_02114cec;
void func_02018648(void *, u32);
void func_0201864c(void *, u32);
void func_02018650(void *, s32);
void func_02018654(void *, u32);
void func_02018658(void *, s32);
void func_0201865c(void *, u8);

void func_0202156c(UnkStruct_0202156c *p) {
    u32 v = *(u32 *)(p->f8 + 0x7e0);
    func_02018648(data_02114cec, *(u32 *)(data_027e0064 + 0xb98));
    func_0201864c(data_02114cec, *(u32 *)(p->f8 + 0x83c));
    func_02018650(data_02114cec, *(s32 *)(p->f8 + 0x7b8) >> 12);
    func_02018654(data_02114cec, v);
    func_02018658(data_02114cec, 0);
    func_0201865c(data_02114cec, p->f212);
}

#pragma thumb reset

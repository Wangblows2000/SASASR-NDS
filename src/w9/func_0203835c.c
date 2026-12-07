#include <nitro/types.h>

#pragma thumb on

extern void func_020d75a4(void);
extern u32 func_020d76dc(s32 id);
extern u32 func_020d76d0(s32 id);
extern u32 func_020d7904(s32 id, u32 lo, u32 hi, s32 n);
extern void func_020d7808(s32 id, u32 p);
extern s32 func_020d7978(s32 id, u32 lo, u32 hi);
extern void func_020d78e4(s32 id, s32 heap);
extern void func_02037f88(void);
extern s32 data_02114fc8;

void func_0203835c(void) {
    u32 lo;
    u32 hi;
    s32 heap;
    func_020d75a4();
    lo = func_020d76dc(0);
    hi = func_020d76d0(0);
    lo = func_020d7904(0, lo, hi, 1);
    func_020d7808(0, lo);
    lo = (lo + 0x1f) & ~0x1f;
    hi = (hi + 0x1f) & ~0x1f;
    heap = func_020d7978(0, lo, hi);
    data_02114fc8 = heap;
    func_020d78e4(0, heap);
    func_020d7808(0, hi);
    func_02037f88();
}

#pragma thumb reset

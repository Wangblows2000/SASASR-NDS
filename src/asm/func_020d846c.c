// asm: hand-written subs/bhs spin-wait loop
#include <nitro/types.h>

asm void func_020d846c(u32 n) {
@loop:
    subs r0, r0, #4
    bhs @loop
    bx lr
}

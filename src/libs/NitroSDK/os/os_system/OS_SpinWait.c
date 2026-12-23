// asm: hand-written subs/bhs spin-wait loop
#include <nitro/types.h>

asm void OS_SpinWait(u32 n) {
@loop:
    subs r0, r0, #4
    bhs @loop
    bx lr
}

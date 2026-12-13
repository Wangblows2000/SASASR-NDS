// asm: hand-written push {r0,lr} call wrapper (stack alignment)
#include <nitro/types.h>

void func_020d80b8(void);

asm void func_020d80a8(void) {
    stmdb sp!, {r0, lr}
    bl func_020d80b8
    ldmia sp!, {r0, lr}
    bx lr
}

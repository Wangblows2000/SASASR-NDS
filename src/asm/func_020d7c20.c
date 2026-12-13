// asm: hand-written push {r0,lr} call pair (stack alignment)
#include <nitro/types.h>

void func_020d7c34(void);
void func_020d7cb4(void);

asm void func_020d7c20(void) {
    stmdb sp!, {r0, lr}
    bl func_020d7c34
    bl func_020d7cb4
    ldmia sp!, {r0, lr}
    bx lr
}

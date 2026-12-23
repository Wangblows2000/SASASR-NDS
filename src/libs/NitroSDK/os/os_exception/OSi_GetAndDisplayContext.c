// asm: hand-written push {r0,lr} call pair (stack alignment)
#include <nitro/types.h>

void OSi_SetExContext(void);
void OSi_DisplayExContext(void);

asm void OSi_GetAndDisplayContext(void) {
    stmdb sp!, {r0, lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmia sp!, {r0, lr}
    bx lr
}

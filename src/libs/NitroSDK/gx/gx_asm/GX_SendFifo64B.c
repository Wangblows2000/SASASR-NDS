// asm: 64-byte block copy into a fixed FIFO address via ldmia!/stmia register blocks, C never emits this
#include <nitro/types.h>

asm void GX_SendFifo64B(const u32 *src, volatile u32 *fifo) {
    stmfd sp!, {r4, r5, r6, r7, r8}
    ldmia r0!, {r2, r3, r4, r5, r6, r7, r8, r12}
    stmia r1, {r2, r3, r4, r5, r6, r7, r8, r12}
    ldmia r0!, {r2, r3, r4, r5, r6, r7, r8, r12}
    stmia r1, {r2, r3, r4, r5, r6, r7, r8, r12}
    ldmfd sp!, {r4, r5, r6, r7, r8}
    bx lr
}

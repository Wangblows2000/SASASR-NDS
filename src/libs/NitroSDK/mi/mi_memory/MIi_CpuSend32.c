// asm: hand-written conditional ldm send loop (fixed destination)
#include <nitro/types.h>

asm void MIi_CpuSend32(const void *src, volatile void *dst, s32 size) {
    add ip, r0, r2
@1:
    cmp r0, ip
    ldmltia r0!, {r2}
    strlt r2, [r1]
    blt @1
    bx lr
}

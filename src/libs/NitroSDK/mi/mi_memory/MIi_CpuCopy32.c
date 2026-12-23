// asm: hand-written conditional ldm/stm copy loop
#include <nitro/types.h>

asm void MIi_CpuCopy32(const void *src, void *dst, s32 size) {
    add ip, r1, r2
@1:
    cmp r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt @1
    bx lr
}

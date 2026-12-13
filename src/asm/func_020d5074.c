// asm: hand-written conditional stm fill loop
#include <nitro/types.h>

asm void func_020d5074(u32 v, void *dst, s32 size) {
    add ip, r1, r2
@1:
    cmp r1, ip
    stmltia r1!, {r0}
    blt @1
    bx lr
}

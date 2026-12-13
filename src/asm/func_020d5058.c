// asm: hand-written conditional-execution copy loop (ldrhlt/strhlt)
#include <nitro/types.h>

asm void func_020d5058(const void *src, void *dst, s32 size) {
    mov ip, #0
@1:
    cmp ip, r2
    ldrlth r3, [r0, ip]
    strlth r3, [r1, ip]
    addlt ip, ip, #2
    blt @1
    bx lr
}

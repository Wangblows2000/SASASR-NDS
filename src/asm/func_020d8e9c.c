// asm: hand-written ARM busy-wait in a Thumb TU; address in ip, which CW never picks here (C gives r1 on every compiler)
#include <nitro/types.h>

extern u32 data_02129b24;

asm void func_020d8e9c(void) {
    ldr ip, =data_02129b24
@1:
    ldr r0, [ip]
    cmp r0, #1
    beq @1
    bx lr
}

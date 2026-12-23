// asm: hand-written ARM busy-wait in a Thumb TU; address in ip, which CW never picks here (C gives r1 on every compiler)
#include <nitro/types.h>

extern u32 sWork_rtc_external;

asm void RtcWaitBusy(void) {
    ldr ip, =sWork_rtc_external
@1:
    ldr r0, [ip]
    cmp r0, #1
    beq @1
    bx lr
}

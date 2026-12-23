// asm: cp15 drain write buffer (mcr c7,c10,4)
#include <nitro/types.h>

asm void DC_WaitWriteBufferEmpty(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    bx lr
}

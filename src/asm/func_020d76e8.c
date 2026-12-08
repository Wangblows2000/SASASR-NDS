// asm: thumb arena-hi lookup; link-time constants (no reloc) + jump table
#include <nitro/types.h>

extern u8 data_0212997c[];
extern u8 data_027e0000[];
u32 func_020d70c4(void);

#pragma thumb on

/* Arena-hi lookup; the DTCM case uses linker-defined absolute constants
   (stack sizes) that the compiler cannot emit as pool words, hence asm.
   The jump-table halfwords are written as the instructions that encode them. */
asm void *func_020d76e8(u32 id) {
    push {r3, lr}
    cmp r0, #6
    bhi @ret0
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #6]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add pc, r0
    lsl r4, r1, #0
    lsl r0, r5, #1
    lsl r0, r2, #0
    lsl r2, r6, #0
    lsl r0, r7, #0
    lsl r0, r4, #1
    lsl r4, r4, #1
    ldr r0, =0x023e0000
    pop {r3, pc}
    ldr r0, =data_0212997c
    ldr r0, [r0, #4]
    cmp r0, #0
    bne @1
    mov r0, #0
    pop {r3, pc}
@1:
    bl func_020d70c4
    mov r1, #0xf
    and r0, r1
    cmp r0, #1
    bne @2
    mov r0, #0
    pop {r3, pc}
@2:
    mov r0, #0x27
    lsl r0, r0, #0x14
    pop {r3, pc}
    mov r0, #2
    lsl r0, r0, #0x18
    pop {r3, pc}
    mov r1, #0xfe
    ldr r0, =data_027e0000
    lsl r1, r1, #6
    add r2, r0, r1
    ldr r1, =0x800
    sub r2, r2, r1
    ldr r1, =0x0
    cmp r1, #0
    bne @3
    ldr r1, =0x027e01a0
    cmp r0, r1
    bhs @end
    add r0, r1, #0
    pop {r3, pc}
@3:
    bge @4
    ldr r0, =0x027e01a0
    sub r0, r0, r1
    pop {r3, pc}
@4:
    sub r0, r2, r1
    pop {r3, pc}
    ldr r0, =0x02fff680
    pop {r3, pc}
    ldr r0, =0x037f8000
    pop {r3, pc}
@ret0:
    mov r0, #0
@end:
    pop {r3, pc}
}

#pragma thumb reset

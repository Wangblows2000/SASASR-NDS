// asm: thumb handler registration; compares against a link-time constant pool word (0, no reloc)
#include <nitro/types.h>

extern u8 SDK_OVERLAY_DIGEST[];
extern u8 fsi_ovt9[];
extern u8 fsi_ovt7[];
int FSi_CompareDigest();
void OS_Terminate();
u32 OS_DisableInterrupts();
void OS_RestoreInterrupts();

#pragma thumb on

asm void FS_AttachOverlayTable(int a, void *b, u32 c) {
    push {r4, r5, r6, lr}
    add r6, r1, #0
    add r4, r0, #0
    add r5, r2, #0
    cmp r6, #0
    beq @set
    cmp r4, #0
    bne @set
    ldr r0, =0x0
    lsl r2, r0, #5
    cmp r5, r2
    beq @chk
    cmp r5, r2
    beq @chk
    b @fail
@chk:
    ldr r0, =SDK_OVERLAY_DIGEST
    add r1, r6, #0
    mov r3, #1
    bl FSi_CompareDigest
    cmp r0, #0
    bne @set
@fail:
    bl OS_Terminate
@set:
    cmp r4, #0
    bne @alt
    ldr r4, =fsi_ovt9
    b @go
@alt:
    ldr r4, =fsi_ovt7
@go:
    bl OS_DisableInterrupts
    str r6, [r4]
    str r5, [r4, #4]
    bl OS_RestoreInterrupts
    pop {r4, r5, r6, pc}
}

#pragma thumb reset

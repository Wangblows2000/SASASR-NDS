// asm: thumb varargs walker; loop counter seeded from a link-time constant pool word (0, no reloc)
#include <nitro/types.h>

extern u8 gScriptArrayType[];
void ScriptArrayType_CreateArray();
void *ScriptMapTree_GetFirst();
void *ScriptMapTree_GetNext();
void ScriptArrayType_SetAt();

#pragma thumb on

asm int ScriptMapType_GetKeys(void *a, void *b, void *c, ...) {
    push {r0, r1, r2, r3}
    push {r3, r4, r5, r6, r7, lr}
    ldr r5, [sp, #0x1c]
    add r6, r2, #0
    ldr r0, =gScriptArrayType
    ldr r2, [r5]
    add r1, r6, #0
    bl ScriptArrayType_CreateArray
    ldrh r1, [r5, #0xc]
    ldr r0, =0xffff
    cmp r1, r0
    beq @arr
    add r0, r5, #4
    bl ScriptMapTree_GetFirst
    add r4, r0, #0
    ldr r5, =0x0
    beq @done
@list:
    add r3, r4, #0
    ldr r0, =gScriptArrayType
    add r1, r6, #0
    add r2, r5, #0
    add r3, #0x10
    bl ScriptArrayType_SetAt
    add r0, r4, #0
    add r5, r5, #1
    bl ScriptMapTree_GetNext
    add r4, r0, #0
    bne @list
    b @done
@arr:
    ldr r0, [r5]
    mov r4, #0
    ldr r7, [r5, #8]
    cmp r0, #0
    ble @done
@loop:
    lsl r3, r4, #4
    ldr r0, =gScriptArrayType
    add r1, r6, #0
    add r2, r4, #0
    add r3, r7, r3
    bl ScriptArrayType_SetAt
    ldr r0, [r5]
    add r4, r4, #1
    cmp r4, r0
    blt @loop
@done:
    mov r0, #1
    pop {r3, r4, r5, r6, r7}
    pop {r3}
    add sp, #0x10
    bx r3
}

#pragma thumb reset

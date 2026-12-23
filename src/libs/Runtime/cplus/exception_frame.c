#include <nitro/types.h>
#include "libs/Runtime/cplus/exception_frame.h"
#include "libs/Runtime/cplus/exception.h"

/* Unwinder context of the CodeWarrior ARM C++ exception runtime
 * (filled by __rethrow, walked by Exception_HandleThrow). */

/* Exception-table lookup result (see Exception_FindRecord). */

#pragma thumb on

u32 Exception_PopStackFrame(ExceptionContext *ctx) {
    u32 skip = 0x10;
    u32 size = ctx->frameSize;
    u32 *p;
    int i;

    if (ctx->hasExtraSave == 0) {
        skip = 0;
    }
    p = (u32 *)(ctx->frame + size - skip);
    for (i = 15; i >= 0; i--) {
        if (ctx->savedRegs & (1 << i)) {
            p--;
            ctx->regs[i] = *p;
        }
    }
    ctx->sp = ctx->frame + size;
    return ctx->regs[14];
}

#pragma thumb reset

/* Unwinder context of the CodeWarrior ARM C++ exception runtime
 * (filled by __rethrow, walked by Exception_HandleThrow). */

/* Exception-table lookup result (see Exception_FindRecord). */

#pragma thumb on

void Exception_ReadFrameInfo(ExceptionContext *ctx, ExceptionContext *info) {
    const u8 *p = (const u8 *)info->object;
    u32 flags = p[0];
    u32 args = flags & 0x40;
    u32 r7;

    ctx->hasFramePointer = args ? 1 : 0;
    ctx->hasExtraSave = (flags & 0x20) ? 1 : 0;
    r7 = flags & 0x80;
    ctx->usesR7 = r7 ? 1 : 0;
    ctx->savedRegs = p[1] << 4;
    ctx->savedRegs |= 0x4000;
    p = Exception_DecodeUnsigned(p + 2, &ctx->frameSize);
    if (args) {
        Exception_DecodeUnsigned(p, &ctx->argSize);
    }
    if (args) {
        if (r7) {
            ctx->frame = ctx->regs[7];
        } else {
            ctx->frame = ctx->regs[11];
        }
    } else {
        ctx->frame = ctx->sp;
    }
}

BOOL __FindExceptionTable(ExceptionContext *info, u32 pc) {
    info->active = (CatchInfo *)__exception_table_start__;
    info->returnAddress = (u32)__exception_table_end__;
    return TRUE;
}

const u8 *Exception_SkipFrameInfo(const u8 *p) {
    u32 val;
    u8 flags = p[0];
    p = Exception_DecodeUnsigned(p + 2, &val);
    if (flags & 0x40) {
        p = Exception_DecodeUnsigned(p, &val);
    }
    return p;
}

#pragma thumb reset

// asm: C++ unwinder resume: reloads r4-r11 and sp from the context and jumps to the landing pad

#pragma thumb on

asm void Exception_JumpToHandler(void *ctx, void *info, u32 addr) {
    ldr r4, [r0, #0x2c]
    ldr r5, [r0, #0x30]
    ldr r6, [r0, #0x34]
    ldr r7, [r0, #0x38]
    ldr r3, [r0, #0x3c]
    mov r8, r3
    ldr r3, [r0, #0x40]
    mov r9, r3
    ldr r3, [r0, #0x44]
    mov r10, r3
    ldr r3, [r0, #0x48]
    mov r11, r3
    ldr r3, [r0, #0x5c]
    mov sp, r3
    ldr r3, [r0, #0x64]
    neg r3, r3
    add sp, r3
    bx r2
}

#pragma thumb reset

// asm: C++ unwinder entry: saves r4-r11, sp and lr into a context on the stack and never returns

#pragma thumb on

asm void __rethrow(void) {
    mov r0, sp
    mov r1, #0x70
    neg r1, r1
    add sp, r1
    str r4, [sp, #0x2c]
    str r5, [sp, #0x30]
    str r6, [sp, #0x34]
    str r7, [sp, #0x38]
    mov r1, r8
    str r1, [sp, #0x3c]
    mov r1, r9
    str r1, [sp, #0x40]
    mov r1, r10
    str r1, [sp, #0x44]
    mov r1, r11
    str r1, [sp, #0x48]
    str r0, [sp, #0x14]
    str r0, [sp, #0x5c]
    mov r0, lr
    str r0, [sp, #0x10]
    mov r0, #0
    str r0, [sp, #0]
    str r0, [sp, #4]
    str r0, [sp, #8]
    mov r0, sp
    bl Exception_HandleThrow
}

#pragma thumb reset


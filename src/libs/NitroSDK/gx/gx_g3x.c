#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_g3x.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void G3X_Init(void) {
    G3X_ClearFifo();
    *(vu32 *)0x04000504 = 0;
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
    *(vu16 *)0x04000060 = 0;
    *(vu32 *)0x04000600 = 0;
    *(vu32 *)0x04000010 = 0;
    *(vu16 *)0x04000060 |= 0x2000;
    *(vu16 *)0x04000060 |= 0x1000;
    *(vu16 *)0x04000060 &= ~0x3002;
    *(vu16 *)0x04000060 = (u16)((*(vu16 *)0x04000060 & ~0x3000) | 0x10);
    *(vu16 *)0x04000060 &= 0xcffb;
    *(vu32 *)0x04000600 |= 0x8000;
    *(vu32 *)0x04000600 = (*(vu32 *)0x04000600 & 0x3fffffff) | 0x80000000;
    G3X_InitMtxStack();
    *(vu32 *)0x04000350 = 0;
    *(vu16 *)0x04000354 = 0x7fff;
    *(vu16 *)0x04000356 = 0;
    *(vu32 *)0x04000358 = 0;
    *(vu16 *)0x0400035c = 0;
    *(vu16 *)0x04000008 &= ~3;
    G3X_InitTable();
    *(vu32 *)0x040004a4 = 0x001f0080;
    *(vu32 *)0x040004a8 = 0;
    *(vu32 *)0x040004ac = 0;
}

void G3X_Reset(void) {
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
    *(vu32 *)0x04000600 |= 0x8000;
    *(vu16 *)0x04000060 |= 0x2000;
    *(vu16 *)0x04000060 |= 0x1000;
    G3X_ResetMtxStack();
    *(vu32 *)0x040004a4 = 0x001f0080;
    *(vu32 *)0x040004a8 = 0;
    *(vu32 *)0x040004ac = 0;
}

void G3X_ClearFifo(void) {
    GXi_NopClearFifo128_((volatile void *)0x04000400);
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
}

void G3X_InitMtxStack(void) {
    u32 a;
    u32 b;
    *(vu32 *)0x04000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV((u8 *)&a)) {
    }
    while (G3X_GetMtxStackLevelPJ((u8 *)&b)) {
    }
    *(vu32 *)0x04000440 = 3;
    *(vu32 *)0x04000454 = 0;
    *(vu32 *)0x04000440 = 0;
    if (b) {
        *(vu32 *)0x04000448 = b;
    }
    *(vu32 *)0x04000454 = 0;
    *(vu32 *)0x04000440 = 2;
    *(vu32 *)0x04000448 = a;
    *(vu32 *)0x04000454 = 0;
}

void G3X_ResetMtxStack(void) {
    u32 a;
    u32 b;
    *(vu32 *)0x04000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV((u8 *)&a)) {
    }
    while (G3X_GetMtxStackLevelPJ((u8 *)&b)) {
    }
    *(vu32 *)0x04000440 = 3;
    *(vu32 *)0x04000454 = 0;
    *(vu32 *)0x04000440 = 0;
    if (b) {
        *(vu32 *)0x04000448 = b;
    }
    *(vu32 *)0x04000440 = 2;
    *(vu32 *)0x04000448 = a;
    *(vu32 *)0x04000454 = 0;
}

void G3X_SetFog(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p0 != 0) {
        *(volatile u16 *)0x400035c = p3;
        *(volatile u16 *)0x4000060 = ((0x80 | (((s32)p2 << 8) | ((s32)p1 << 6))) | (-16193 & *(volatile u16 *)0x4000060));
        return;
    }
    *(volatile u16 *)0x4000060 = (0xcf7f & *(volatile u16 *)0x4000060);
}

void G3X_SetFogTable(s32 p0) {
    MI_Copy32B((const void *)p0, (void *)0x4000360);
}

void G3X_SetToonTable(s32 p0) {
    MIi_CpuCopy16((const void *)p0, (void *)0x4000380, 0x40);
}

void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 id, BOOL fog) {
    u32 v = color | (alpha << 16) | (id << 24);
    if (fog) {
        v |= 0x8000;
    }
    *(vu32 *)0x04000350 = v;
    *(vu16 *)0x04000354 = depth;
}

void G3X_InitTable(void) {
    s32 i;
    if ((*(u32 *)GXi_DmaId) != (u32)-1) {
        MIi_DmaFill32Async((*(u32 *)GXi_DmaId), (u32)(volatile void *)0x04000330, 0, 0x10, NULL, NULL, TRUE);
        MIi_DmaFill32((*(u32 *)GXi_DmaId), (u32)(volatile void *)0x04000360, 0, 0x60, TRUE);
    } else {
        MIi_CpuClear32(0, (void *)(volatile void *)0x04000330, 0x10);
        MIi_CpuClear32(0, (void *)(volatile void *)0x04000360, 0x60);
    }
    for (i = 0; i < 32; i++) {
        *(vu32 *)0x040004d0 = 0;
    }
}

s32 G3X_GetMtxStackLevelPV(u8 *p0) {
    if ((((u32)0x4000600 >> 0xc) & *(volatile u32 *)0x4000600) != 0) {
        return -1;
    }
    *(u32 *)p0 = ((u32)(0x1f00 & *(volatile u32 *)0x4000600) >> 8);
    return 0;
}

s32 G3X_GetMtxStackLevelPJ(u8 *p0) {
    if ((((u32)0x4000600 >> 0xc) & *(volatile u32 *)0x4000600) != 0) {
        return -1;
    }
    *(u32 *)p0 = ((u32)(((u32)0x4000600 >> 0xd) & *(volatile u32 *)0x4000600) >> 0xd);
    return 0;
}

void G3X_SetDisp1DotDepth(s32 p0) {
    *(volatile u16 *)0x4000610 = (((s32)(s32)p0 >> 9) & 0x7fff);
}

#pragma thumb reset

// asm: GX FIFO zero fill: repeated stmia {r1-r3,r12} C never emits

asm void GXi_NopClearFifo128_(volatile void *p) {
    mov r1, #0
    mov r2, #0
    mov r3, #0
    mov r12, #0
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    stmia r0, {r1, r2, r3, r12}
    bx lr
}


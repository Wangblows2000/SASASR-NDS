#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void MBi_CommParentSendData(void) {
    u16 m[5];
    u16 i;
    int r;

    MIi_CpuClear16(0, m, sizeof(m));
    for (i = 1; i <= 15; i++) {
        switch (gMBParentWork->state[i]) {
        case 2:
            m[0] |= (u16)(1 << i);
            break;
        case 5:
            m[1] |= (u16)(1 << i);
            break;
        case 4:
            m[2] |= (u16)(1 << i);
            break;
        case 8:
            m[3] |= (u16)(1 << i);
            break;
        case 11:
            m[4] |= (u16)(1 << i);
            break;
        }
    }
    if (m[3]) {
        r = ((int (*)(u32, u32))MBi_CommParentSendMsg)(5, m[3]);
    } else if (m[0]) {
        r = ((int (*)(u32, u32))MBi_CommParentSendMsg)(1, m[0]);
    } else if (m[4]) {
        r = ((int (*)(u32, u32))MBi_CommParentSendMsg)(6, m[4]);
    } else if (m[2]) {
        r = ((int (*)(u32, u32))MBi_CommParentSendMsg)(2, m[2]);
    } else if (m[1]) {
        r = MBi_CommParentSendDLFileInfo();
    } else {
        r = MBi_CommParentSendBlock();
    }
    if (r == 0x15) {
        ((int (*)(u32, u32))MBi_CommParentSendMsg)(0, 0xffff);
    }
}

void MBi_calc_sendblock(u32 aid) {
    u8 *e;
    u16 cur;
    u16 ref;
    if (!(sNextBlockFlags_mb_parent & (1 << aid))) {
        return;
    }
    if (((u8 (*)[0x5d4])(*(u8 * *)&gMBParentWork))[aid][0x1d52] == 0) {
        return;
    }
    e = (*(u8 * *)&gMBParentWork) + aid * 0x5d4;
    if (*(u16 *)(e + 0x1d4c) == 0) {
        return;
    }
    cur = *(u16 *)(e + 0x1d48);
    ref = *(u16 *)(e + 0x1d4a);
    if (ref <= cur && cur <= ref + 2) {
        *(u16 *)(e + 0x1d48) = *(volatile u16 *)(e + 0x1d48) + 1;
    } else {
        *(u16 *)(e + 0x1d48) = ref;
    }
}

s32 MBi_calc_nextblock(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((u32)(s32)p1 <= (u32)(s32)p0) {
        v0 = (s32)p0;
    }
    return ((u32)(v0 << 0x10) >> 0x10);
}

s32 IsChildAidValid(s32 p0) {
    if ((u32)(s32)p0 >= (u32)1) {
        if ((u32)(s32)p0 <= (u32)0xf) {
            return 1;
        }
    }
    return 0;
}

void MBi_CommCallParentError(void *a, u16 v) {
    u16 t = v;
    MBi_CommChangeParentStateCallbackOnly(a, (void *)0xd, &t);
}
#pragma thumb reset


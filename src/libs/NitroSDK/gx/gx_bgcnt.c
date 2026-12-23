#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_bgcnt.h"

#pragma thumb on

s32 G2_GetBG0ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x4000008) >> 8) << 0xb) + ((((u32)(0x38000000 & *(volatile u32 *)0x4000000) >> 0x1b) << 0x10) + 0x6000000));
}

s32 G2S_GetBG0ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x4001008) >> 8) << 0xb) + 0x6200000);
}

s32 G2_GetBG1ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x400000a) >> 8) << 0xb) + ((((u32)(0x38000000 & *(volatile u32 *)0x4000000) >> 0x1b) << 0x10) + 0x6000000));
}

s32 G2S_GetBG1ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x400100a) >> 8) << 0xb) + 0x6200000);
}

#pragma thumb reset

void *G2_GetBG2ScrPtr(void) {
    u32 mode = *(vu32 *)0x04000000 & 7;
    u32 cnt = *(vu16 *)0x0400000c;
    u32 off = ((*(vu32 *)0x04000000 & 0x38000000) >> 27) << 16;
    u32 base = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x06000000 + off + (base << 11));
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06000000 + (base << 14));
        } else {
            return (void *)(0x06000000 + off + (base << 11));
        }
    case 6:
        return (void *)0x06000000;
    default:
        return NULL;
    }
}

void *G2_GetBG3ScrPtr(void) {
    u32 mode = *(vu32 *)0x04000000 & 7;
    u32 cnt = *(vu16 *)0x0400000e;
    u32 off = ((*(vu32 *)0x04000000 & 0x38000000) >> 27) << 16;
    u32 base = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x06000000 + off + (base << 11));
    case 3:
    case 4:
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06000000 + (base << 14));
        } else {
            return (void *)(0x06000000 + off + (base << 11));
        }
    case 6:
        return NULL;
    default:
        return NULL;
    }
}

#pragma thumb on

s32 G2_GetBG0CharPtr(void) {
    return ((((s32)(0x3c & *(volatile u16 *)0x4000008) >> 2) << 0xe) + ((((u32)(0x7000000 & *(volatile u32 *)0x4000000) >> 0x18) << 0x10) + 0x6000000));
}

s32 G2S_GetBG0CharPtr(void) {
    return ((((s32)(0x3c & *(volatile u16 *)0x4001008) >> 2) << 0xe) + 0x6200000);
}

s32 G2_GetBG1CharPtr(void) {
    return ((((s32)(0x3c & *(volatile u16 *)0x400000a) >> 2) << 0xe) + ((((u32)(0x7000000 & *(volatile u32 *)0x4000000) >> 0x18) << 0x10) + 0x6000000));
}

s32 G2S_GetBG1CharPtr(void) {
    return ((((s32)(0x3c & *(volatile u16 *)0x400100a) >> 2) << 0xe) + 0x6200000);
}

void *G2_GetBG2CharPtr(void) {
    s32 mode = *(vu32 *)0x04000000 & 7;
    u32 cnt = *(vu16 *)0x0400000c;
    if (mode < 5 || !(cnt & 0x80)) {
        return (void *)(0x06000000 + (((*(vu32 *)0x04000000 & 0x07000000) >> 24) << 16) + (((cnt & 0x3c) >> 2) << 14));
    }
    return NULL;
}

void *G2_GetBG3CharPtr(void) {
    s32 mode = *(vu32 *)0x04000000 & 7;
    u32 cnt = *(vu16 *)0x0400000e;
    if (mode < 3 || (mode < 6 && !(cnt & 0x80))) {
        return (void *)(0x06000000 + (((*(vu32 *)0x04000000 & 0x07000000) >> 24) << 16) + (((cnt & 0x3c) >> 2) << 14));
    }
    return NULL;
}

#pragma thumb reset


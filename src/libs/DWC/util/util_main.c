#include <nitro/types.h>
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/bm/dwc_bm_init.h"
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_irq.h"
#include "libs/DWC/util/util_led.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_obj_vram.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/DWC/util/util_vram.h"
#include "libs/NitroSDK/fs/fs_api.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_g2.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/rtc/external.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSDK/spi/tp.h"

typedef struct UnkStruct_0212028c_DWCUtil_GetStartMenu UnkStruct_0212028c_DWCUtil_GetStartMenu;
typedef struct UnkStruct_0212028c_DWCUtil_InitSystem UnkStruct_0212028c_DWCUtil_InitSystem;
typedef struct UnkStruct_0212028c_DWCUtil_SetParams UnkStruct_0212028c_DWCUtil_SetParams;
typedef struct UnkStruct_0212028c_DWC_StartUtility UnkStruct_0212028c_DWC_StartUtility;

struct UnkStruct_0212028c_DWCUtil_GetStartMenu { u32 f0; u32 f4; u32 b0 : 4; u32 rest : 28; };

struct UnkStruct_0212028c_DWCUtil_InitSystem {
    u8 f0;          /* 0x00 */
    u8 done;        /* 0x01 */
    u8 pad2[2];
    void *f4;       /* 0x04 */
    union {
        u32 w;
        struct {
            u32 lo : 4;
            u32 hi : 28;
        } b;
    } f8;           /* 0x08 */
    void (*cb)(void); /* 0x0c */
};

struct UnkStruct_0212028c_DWCUtil_SetParams {
    u8 f0;          /* 0x00 */
    u8 done;        /* 0x01 */
    u8 pad2[2];
    void *f4;       /* 0x04 */
    union {
        u32 w;
        struct {
            u32 lo : 4;
            u32 hi : 28;
        } b;
    } f8;           /* 0x08 */
    void (*cb)(void); /* 0x0c */
};

struct UnkStruct_0212028c_DWC_StartUtility {
    u8 f0;          /* 0x00 */
    u8 done;        /* 0x01 */
    u8 pad2[2];
    void *f4;       /* 0x04 */
    union {
        u32 w;
        struct {
            u32 lo : 4;
            u32 hi : 28;
        } b;
    } f8;           /* 0x08 */
    void (*cb)(void); /* 0x0c */
};

#pragma thumb on

s32 DWC_StartUtility(void *p, s32 a, u32 b) {
    s32 old;
    s32 ret;
    (*(UnkStruct_0212028c_DWC_StartUtility *)&gDWCUtil).f4 = p;
    if (!DWCUtil_SetParams(a, b)) {
        return -1;
    }
    old = DWC_Auth_GetServerUrl();
    DWC_Auth_SetServerUrl((s32)data_0210da08);
    (*(UnkStruct_0212028c_DWC_StartUtility *)&gDWCUtil).done = 0;
    DWCUtil_InitSystem();
    DWCUtil_InitGraphics();
    DWCUtilSound_Init();
    DWCUtil_SetState((s32)DWCUtilBoot_Init);
    ret = 0;
    do {
        DWCUtilInput_Update();
        (*(UnkStruct_0212028c_DWC_StartUtility *)&gDWCUtil).cb();
        DWCUtilTask_Run(ret);
        DWCUtilInput_UpdateLid();
        DWCUtilLed_Update();
        OS_WaitVBlankIntr();
    } while ((*(UnkStruct_0212028c_DWC_StartUtility *)&gDWCUtil).done == 0);
    DWCUtil_Shutdown();
    DWC_Auth_SetServerUrl(old);
    return ret;
}

BOOL DWCUtil_SetParams(s32 a, u32 b) {
    (*(UnkStruct_0212028c_DWCUtil_SetParams *)&gDWCUtil).f0 = a;
    (*(UnkStruct_0212028c_DWCUtil_SetParams *)&gDWCUtil).f8.w = b;
    if (a < 0 || a > 6) {
        return FALSE;
    }
    if ((*(UnkStruct_0212028c_DWCUtil_SetParams *)&gDWCUtil).f8.b.lo > 1) {
        return FALSE;
    }
    if ((*(UnkStruct_0212028c_DWCUtil_SetParams *)&gDWCUtil).f8.b.hi & 2) {
        return FALSE;
    }
    if (a != 0 && ((*(UnkStruct_0212028c_DWCUtil_SetParams *)&gDWCUtil).f8.b.hi & 1)) {
        return FALSE;
    }
    if (a == 0 && !((*(UnkStruct_0212028c_DWCUtil_SetParams *)&gDWCUtil).f8.b.hi & 1)) {
        return FALSE;
    }
    return TRUE;
}

void DWCUtil_InitSystem(void) {
    void *buf;
    s32 z;
    u16 ime = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    GX_DispOff();
    *(vu32 *)0x04001000 &= 0xfffeffff;
    if (!OS_IsTickAvailable()) {
        OS_Terminate();
    }
    if (!OS_IsAlarmAvailable()) {
        OS_Terminate();
    }
    z = 0;
    GX_VBlankIntr(0);
    FX_Init();
    FS_Init(z - 1);
    TP_Init();
    RTC_Init();
    GX_DispOff();
    *(vu32 *)0x04001000 &= 0xfffeffff;
    DWCUtilVram_Init();
    DWCUtilHeap_Init((s32)(*(UnkStruct_0212028c_DWCUtil_InitSystem *)&gDWCUtil).f4);
    DWCUtilIrq_Init();
    DWCUtilTask_Init();
    DWCUtilFile_Init();
    DWCUtilInput_Init();
    DWCUtilFade_Init();
    buf = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x700, 0x20);
    ((void (*)(void))DWC_BM_Init)();
    DWCUtilHeap_FreeAndClear((u8 *)&buf);
}

#pragma thumb reset

#define REG32_0207eea0(a) (*(vu32 *)(a))
#define REG16_0207eea0(a) (*(vu16 *)(a))

#pragma thumb on
void DWCUtil_InitGraphics(void)
{
    GX_VBlankIntr(0);
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetGraphicsMode(1, 0, 0);

    REG32_0207eea0(0x04000000) &= 0xffffe0ff;
    REG32_0207eea0(0x04000000) &= 0xffff1fff;
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    REG32_0207eea0(0x04000000) = (REG32_0207eea0(0x04000000) & 0xffcfffef) | 0x00200010;
    REG16_0207eea0(0x04000008) &= 0xffbf;
    REG16_0207eea0(0x0400000a) &= 0xffbf;
    REG16_0207eea0(0x0400000c) &= 0xffbf;
    REG16_0207eea0(0x0400000e) &= 0xffbf;
    REG32_0207eea0(0x04000010) = 0;
    REG32_0207eea0(0x04000014) = 0;
    REG32_0207eea0(0x04000018) = 0;
    REG32_0207eea0(0x0400001c) = 0;
    G2x_SetBlendBrightness_((u8 *)0x04000050, 0x3f, 0x10);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    GXS_SetGraphicsMode(0);

    REG32_0207eea0(0x04001000) &= 0xffffe0ff;
    REG32_0207eea0(0x04001000) &= 0xffff1fff;
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    REG32_0207eea0(0x04001000) = (REG32_0207eea0(0x04001000) & 0xffcfffef) | 0x10;
    REG16_0207eea0(0x04001008) &= 0xffbf;
    REG16_0207eea0(0x0400100a) &= 0xffbf;
    REG16_0207eea0(0x0400100c) &= 0xffbf;
    REG16_0207eea0(0x0400100e) &= 0xffbf;
    REG32_0207eea0(0x04001010) = 0;
    REG32_0207eea0(0x04001014) = 0;
    REG32_0207eea0(0x04001018) = 0;
    REG32_0207eea0(0x0400101c) = 0;
    G2x_SetBlendBrightness_((u8 *)0x04001050, 0x3f, 0x10);

    REG16_0207eea0(0x04000008) = (REG16_0207eea0(0x04000008) & 0x43) | 0x0c00;
    REG16_0207eea0(0x0400000a) = (REG16_0207eea0(0x0400000a) & 0x43) | 0x0d08;
    REG16_0207eea0(0x0400000c) = (REG16_0207eea0(0x0400000c) & 0x43) | 0x0e10;
    REG16_0207eea0(0x0400000e) = (REG16_0207eea0(0x0400000e) & 0x43) | 0x0f10;
    REG16_0207eea0(0x04001008) = (REG16_0207eea0(0x04001008) & 0x43) | 0x0c00;
    REG16_0207eea0(0x0400100a) = (REG16_0207eea0(0x0400100a) & 0x43) | 0x0d00;
    REG16_0207eea0(0x0400100c) = (REG16_0207eea0(0x0400100c) & 0x43) | 0x0e00;
    REG16_0207eea0(0x0400100e) = (REG16_0207eea0(0x0400100e) & 0x43) | 0x0f00;

    REG32_0207eea0(0x04000000) &= 0xc7ffffff;
    REG32_0207eea0(0x04000000) &= 0xf8ffffff;
    REG16_0207eea0(0x04000304) &= ~0x8000;
    DWCUtilText_Init();
    DWCUtilOam_Init();
    DWCUtilObjVram_Init();
    DWCUtilObj_Init();
    GX_DispOn();
    REG32_0207eea0(0x04001000) |= 0x10000;
    GX_VBlankIntr(1);
}

void DWCUtil_Shutdown(void) {
    ((s32 (*)())GX_DispOff)();
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0xfffeffff & t0);
    ((s32 (*)())DWCUtilLed_Restore)((0xfffeffff & t0), t0, 0x4001000);
    ((s32 (*)())PM_SetLCDPower)(1);
    DWCUtilInput_Shutdown();
    DWCUtilIrq_Shutdown();
    DWCUtilSound_Shutdown();
    DWCUtilObj_Shutdown();
    DWCUtilOam_Shutdown();
    DWCUtilText_Shutdown();
    DWCUtilFade_Shutdown();
    DWCUtilFile_Shutdown();
    DWCUtilTask_Shutdown();
    DWCUtilHeap_Shutdown();
    DWCUtilVram_Shutdown();
}

void DWCUtil_SetState(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0xc) = p0;
}

void DWCUtil_SetTransition(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x10) = p0;
    *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x14) = p1;
}

void DWCUtil_GetTransition(u8 *p0, u8 *p1) {
    if ((s32)p0 != 0) {
        *(u32 *)p0 = *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x10);
    }
    if ((s32)p1 != 0) {
        *(u32 *)p1 = *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x14);
    }
}

void DWCUtil_SetSceneArgs(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x18) = p0;
    *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x1c) = p1;
}

void DWCUtil_GetSceneArgs(u8 *p0, u8 *p1) {
    if ((s32)p0 != 0) {
        *(u32 *)p0 = *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x18);
    }
    if ((s32)p1 != 0) {
        *(u32 *)p1 = *(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x1c);
    }
}

s32 DWCUtil_GetLanguage(void) {
    return *(u8 *)((u8 *)&gDWCUtil);
}

u32 DWCUtil_GetStartMenu(void) {
    return (*(UnkStruct_0212028c_DWCUtil_GetStartMenu *)&gDWCUtil).b0;
}

s32 DWCUtil_HasOption(s32 p0) {
    if (((s32)p0 & ((u32)*(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x8) >> 4)) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtil_RequestExit(void) {
    *(u8 *)((u8 *)((u8 *)&gDWCUtil) + 0x1) = 1;
}

s32 DWCUtil_GetLanguageCode(void) {
    s32 t0 = *(u8 *)((u8 *)&gDWCUtil);
    if (t0 == 6) {
        return 0x38;
    }
    if (t0 == 1) {
        if ((2 & ((u32)*(u32 *)((u8 *)((u8 *)&gDWCUtil) + 0x8) >> 4)) == 0) {
            return 0x37;
        }
    }
    return ((u32)((t0 + 0x31) << 0x18) >> 0x18);
}

#pragma thumb reset


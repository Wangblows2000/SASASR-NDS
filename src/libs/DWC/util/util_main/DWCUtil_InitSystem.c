#include <nitro/types.h>
#include <w27/w27.h>

#pragma thumb on

void GX_DispOff(void);
BOOL OS_IsTickAvailable(void);
BOOL OS_IsAlarmAvailable(void);
void OS_Terminate(void);
void GX_VBlankIntr(s32 a);
void FX_Init(void);
void FS_Init(s32 a);
void TP_Init(void);
void RTC_Init(void);
void DWCUtilVram_Init(void);
void DWCUtilHeap_Init(void *p);
void DWCUtilIrq_Init(void);
void DWCUtilTask_Init(void);
void DWCUtilFile_Init(void);
void DWCUtilInput_Init(void);
void DWCUtilFade_Init(void);
void *DWCUtilHeap_Alloc(u32 size, u32 align);
void DWC_BM_Init(void);
void DWCUtilHeap_FreeAndClear(void **p);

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
    DWCUtilHeap_Init(gDWCUtil.f4);
    DWCUtilIrq_Init();
    DWCUtilTask_Init();
    DWCUtilFile_Init();
    DWCUtilInput_Init();
    DWCUtilFade_Init();
    buf = DWCUtilHeap_Alloc(0x700, 0x20);
    DWC_BM_Init();
    DWCUtilHeap_FreeAndClear(&buf);
}

#pragma thumb reset

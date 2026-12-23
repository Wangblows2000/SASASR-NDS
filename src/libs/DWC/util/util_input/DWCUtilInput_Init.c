#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkStruct_021203a8;

typedef struct {
    u32 a;
    u32 b;
} UnkBuf_0208d6a4;

extern UnkStruct_021203a8 sInput_util_input;
extern void *DWCUtilHeap_Alloc(u32 size, s32 align);
extern BOOL TP_GetUserInfo(UnkBuf_0208d6a4 *b);
extern void OS_Terminate(void);
extern void TP_SetCalibrateParam(UnkBuf_0208d6a4 *b);
extern void TP_RequestAutoSamplingStartAsync(s32 a, s32 b, void *p, s32 c);
extern void TP_WaitBusy(s32 a);
extern BOOL TP_CheckError(s32 a);
extern void DWCUtilInput_Update(void);

void DWCUtilInput_Init(void) {
    UnkBuf_0208d6a4 buf;
    sInput_util_input.f4 = DWCUtilHeap_Alloc(0x3a, 4);
    if (!TP_GetUserInfo(&buf)) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(&buf);
    TP_RequestAutoSamplingStartAsync(0, 4, sInput_util_input.f4, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2)) {
        OS_Terminate();
    }
    DWCUtilInput_Update();
}

#pragma thumb reset

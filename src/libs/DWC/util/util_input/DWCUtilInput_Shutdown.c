#include <nitro/types.h>

#pragma thumb on

extern void *data_021203ac;
extern void TP_RequestAutoSamplingStopAsync(void);
extern void TP_WaitBusy(s32 a);
extern BOOL TP_CheckError(s32 a);
extern void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilInput_Shutdown(void) {
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(4);
    } while (TP_CheckError(4));
    DWCUtilHeap_FreeAndClear(&data_021203ac);
}

#pragma thumb reset

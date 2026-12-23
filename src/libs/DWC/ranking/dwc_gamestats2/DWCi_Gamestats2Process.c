#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
    s32 unk8;
    u8 pad[0x48];
    u32 unk54;
} UnkStruct_0210e9e4;
extern UnkStruct_0210e9e4 sWork_dwc_gamestats2;
void DWCi_Gamestats2ProgressCallback(void);
void DWCi_Gamestats2CompletedCallback(void);
s32 DWC_GetGHTTPDataEx(u32, u32, u32, void *, void *, u32);
BOOL DWC_ProcessGHTTP(void);
void DWCi_Gamestats2SetError(void);

s32 DWCi_Gamestats2Process(void) {
    switch (sWork_dwc_gamestats2.state) {
    case 0:
        break;
    case 1:
        DWCi_Gamestats2SetError();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        sWork_dwc_gamestats2.unk8 = DWC_GetGHTTPDataEx(sWork_dwc_gamestats2.unk54, 0, 0, DWCi_Gamestats2ProgressCallback, DWCi_Gamestats2CompletedCallback, 0);
        if (sWork_dwc_gamestats2.unk8 >= 0) {
            sWork_dwc_gamestats2.state = 5;
        } else {
            DWCi_Gamestats2SetError();
        }
        break;
    case 5:
        if (DWC_ProcessGHTTP() == 0) {
            DWCi_Gamestats2SetError();
        }
        break;
    case 6:
        sWork_dwc_gamestats2.unk8 = DWC_GetGHTTPDataEx(sWork_dwc_gamestats2.unk54, 0, 0, DWCi_Gamestats2ProgressCallback, DWCi_Gamestats2CompletedCallback, 0);
        if (sWork_dwc_gamestats2.unk8 >= 0) {
            sWork_dwc_gamestats2.state = 7;
        } else {
            DWCi_Gamestats2SetError();
        }
        break;
    case 7:
        if (DWC_ProcessGHTTP() == 0) {
            DWCi_Gamestats2SetError();
        }
        break;
    case 8:
        break;
    }
    return sWork_dwc_gamestats2.state;
}

#pragma thumb reset

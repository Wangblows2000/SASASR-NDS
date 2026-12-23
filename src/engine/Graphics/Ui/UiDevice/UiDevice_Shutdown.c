#include <nitro/types.h>
typedef struct {
    s32 f0;
    void *f4;
    void *f8;
} UnkStruct_0211bb34;
extern UnkStruct_0211bb34 gUiDevice;
void NNS_GfdResetLnkPlttVramState(void);
void NNS_GfdResetLnkTexVramState(void);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForTex(void);
void MIi_CpuClearFast(u32 v, void *d, u32 n);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void _ZdaPv(void *p);
#pragma thumb on
void UiDevice_Shutdown(void) {
    NNS_GfdResetLnkPlttVramState();
    NNS_GfdResetLnkTexVramState();
    GX_ResetBankForTexPltt();
    GX_ResetBankForTex();
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    *(vu16 *)0x04000304 |= 0x8000;
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    _ZdaPv(gUiDevice.f8);
    gUiDevice.f8 = 0;
    _ZdaPv(gUiDevice.f4);
    gUiDevice.f4 = 0;
}
#pragma thumb reset
